#include <fstream>
#include <iostream>
#include <pqxx/pqxx>
#include <string>
#include <unordered_map>

using namespace std;

// Загружаем параметры подключения из файла config.txt
unordered_map<string, string> loadConfig(const string& filename) {
    unordered_map<string, string> config;
    ifstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Ошибка: не удалось открыть файл конфигурации: " + filename);
    }
    string line;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#')
            continue;
        size_t eq = line.find('=');
        if (eq != string::npos) {
            config[line.substr(0, eq)] = line.substr(eq + 1);
        }
    }
    return config;
}

// Формируем строку подключения к PostgreSQL
string buildConnectionString(const unordered_map<string, string>& config) {
    return "host=" + config.at("host") + " port=" + config.at("port") +
           " dbname=" + config.at("dbname") + " user=" + config.at("user") +
           " password=" + config.at("password");
}

// Выводим все эпизоды с указанием локации действия
void queryEpisodesByLocation(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // в результат попадут только те эпизоды, у которых есть локация
    auto res = txn.exec(R"(
        SELECT episodes.title, locations.name
        FROM episodes
        JOIN locations ON episodes.location_id = locations.id;
    )");
    cout << "1. Эпизоды и их локации:" << endl;
    for (const auto& r : res)
        cout << "  - " << r[0].c_str() << " → " << r[1].c_str() << "" << endl;
    txn.commit();
}

// Показываем, какие артефакты принадлежат каждому персонажу
void queryCharactersWithArtifacts(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // LEFT JOIN artifacts — левое соединение: все персонажи попадут в результат, даже если у них
    // нет артефактов
    // ORDER BY characters.name — сортировка по имени персонажа (А→Я)
    auto res = txn.exec(R"(
        SELECT characters.name, artifacts.name
        FROM characters
        LEFT JOIN artifacts ON characters.id = artifacts.owner_id
        ORDER BY characters.name;
    )");
    cout << endl << "2. Персонажи и их артефакты:" << endl;
    for (const auto& r : res) {
        string art = r[1].is_null() ? "ничего" : r[1].c_str();
        cout << "  - " << r[0].c_str() << " владеет: " << art << "" << endl;
    }
    txn.commit();
}

// Подсчитываем количество созданных рецептов для каждого автора (только те, у кого >0)
void queryRecipeCountByCreator(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // COUNT(recipes.id) — считает количество рецептов у персонажа
    // AS recipes — псевдоним для результата подсчёта
    // LEFT JOIN recipes — соединяет персонажей с их рецептами
    // GROUP BY characters.name — группирует строки по имени персонажа
    // HAVING COUNT(...) > 0 — фильтрует группы после агрегации (в отличие от WHERE, который
    // работает до)
    //  ORDER BY recipes DESC — сортировка по убыванию количества рецептов

    auto res = txn.exec(R"(
        SELECT characters.name, COUNT(recipes.id) AS recipes
        FROM characters
        LEFT JOIN recipes ON characters.id = recipes.creator_id
        GROUP BY characters.name
        HAVING COUNT(recipes.id) > 0
        ORDER BY recipes DESC;
    )");
    cout << endl << "3. Создатели рецептов (имеющие хотя бы один):" << endl;
    for (const auto& r : res)
        cout << "  - " << r[0].c_str() << ": " << r[1].as<int>() << "" << endl;
    txn.commit();
}

// Находим эпизоды, в которых участвуют как минимум два мишки Гамми
void queryEpisodesWithMultipleGummi(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // WHERE characters.clan_or_group = 'Мишки Гамми' — фильтрация до группировки
    // GROUP BY episodes.id, episodes.title — группировка по эпизоду
    // HAVING COUNT(...) >= 2 — оставить только те эпизоды, где таких мишек ≥2
    auto res = txn.exec(R"(
        SELECT episodes.title, COUNT(episode_characters.character_id) AS gummi_count
        FROM episodes
        JOIN episode_characters ON episodes.id = episode_characters.episode_id
        JOIN characters ON episode_characters.character_id = characters.id
        WHERE characters.clan_or_group = 'Мишки Гамми'
        GROUP BY episodes.id, episodes.title
        HAVING COUNT(episode_characters.character_id) >= 2;
    )");
    cout << endl << "4. Эпизоды с участием ≥2 мишек Гамми:" << endl;
    for (const auto& r : res)
        cout << "  - " << r[0].c_str() << " (" << r[1].as<int>() << " мишек)" << endl;
    txn.commit();
}

// Выводим все эпизоды, в которых появляются злодеи
void queryVillainEpisodes(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // DISTINCT — убирает дубликаты
    auto res = txn.exec(R"(
        SELECT DISTINCT episodes.title
        FROM episodes
        JOIN episode_characters ON episodes.id = episode_characters.episode_id
        JOIN characters ON episode_characters.character_id = characters.id
        WHERE characters.alignment = 'Зло';
    )");
    cout << endl << "5. Эпизоды с антагонистами:" << endl;
    for (const auto& r : res)
        cout << "  - " << r[0].c_str() << "" << endl;
    txn.commit();
}

// Вычисляем среднее количество эпизодов, снятых в одной локации
void queryAverageEpisodesPerLocation(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // AVG(ep_count) — вычисляет среднее значение по всем локациям
    // COUNT(*) AS ep_count — считает, сколько эпизодов у каждой локации
    // WHERE location_id IS NOT NULL — исключает эпизоды без локации
    // GROUP BY location_id — группирует по локации
    // AS sub — имя для производной таблицы

    auto res = txn.exec(R"(
        SELECT AVG(ep_count) FROM (
            SELECT location_id, COUNT(*) AS ep_count
            FROM episodes
            WHERE location_id IS NOT NULL
            GROUP BY location_id
        ) AS sub;
    )");
    cout << endl << "6. Среднее число эпизодов на локацию: " << res[0][0].as<float>() << "" << endl;
    txn.commit();
}

// Находим персонажей, создавших рецепты, содержащие слово «Гамми»
void queryGummiCreators(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // SELECT DISTINCT creator_id — уникальные ID создателей
    // WHERE name LIKE '%Гамми%' — поиск по шаблону: название содержит «Гамми»
    auto res = txn.exec(R"(
        SELECT characters.name
        FROM characters
        WHERE characters.id IN (
            SELECT DISTINCT creator_id
            FROM recipes
            WHERE name LIKE '%Гамми%'
        );
    )");
    cout << endl << "7. Создатели рецептов, связанных с Гамми:" << endl;
    for (const auto& r : res)
        cout << "  - " << r[0].c_str() << "" << endl;
    txn.commit();
}

// Выводим персонажей, которые не создали ни одного рецепта
void queryCharactersWithoutRecipes(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // NOT IN — возвращает персонажей, чьих ID нет в списке создателей
    auto res = txn.exec(R"(
        SELECT characters.name FROM characters
        WHERE characters.id NOT IN (
            SELECT recipes.creator_id
            FROM recipes
            WHERE recipes.creator_id IS NOT NULL
        );
    )");
    cout << endl << "8. Персонажи, не создавшие ни одного рецепта:" << endl;
    for (const auto& r : res)
        cout << "  - " << r[0].c_str() << "" << endl;
    txn.commit();
}

// Определяем локацию с наибольшим числом эпизодов
void queryMostActiveLocation(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // LEFT JOIN — включает локации без эпизодов
    // COUNT(episodes.id) — считает только непустые эпизоды (NULL не учитывается)
    // GROUP BY — по локации
    // ORDER BY cnt DESC LIMIT 1 — получаем одну строку с максимальным значением
    auto res = txn.exec(R"(
        SELECT locations.name, COUNT(episodes.id) AS cnt
        FROM locations
        LEFT JOIN episodes ON locations.id = episodes.location_id
        GROUP BY locations.id, locations.name
        ORDER BY cnt DESC
        LIMIT 1;
    )");
    cout << endl << "9. Самая активная локация:" << endl;
    if (!res.empty())
        cout << "  - " << res[0][0].c_str() << " (" << res[0][1].as<int>() << " эпизодов)" << endl;
    txn.commit();
}

// Выводим рецепты с заданными эффектами и их создателей
void queryRecipesWithEffect(pqxx::connection& conn) {
    pqxx::work txn(conn);
    // JOIN characters — получаем имя создателя рецепта
    // WHERE ... IN (...) — фильтрация по списку допустимых значений
    auto res = txn.exec(R"(
        SELECT recipes.name, recipes.effect, characters.name AS creator
        FROM recipes
        JOIN characters ON recipes.creator_id = characters.id
        WHERE recipes.effect IN ('Суперпрыжки', 'Мутация');
    )");
    cout << endl << "10. Рецепты с ключевыми эффектами:" << endl;
    for (const auto& r : res)
        cout << "  - " << r[0].c_str() << " (" << r[1].c_str() << ") — " << r[2].c_str() << ""
             << endl;
    txn.commit();
}

int main() {
    try {
        auto config = loadConfig("config.txt");
        auto connStr = buildConnectionString(config);
        pqxx::connection conn(connStr);
        cout << "Подключение к PostgreSQL установлено." << endl;

        queryEpisodesByLocation(conn);
        queryCharactersWithArtifacts(conn);
        queryRecipeCountByCreator(conn);
        queryEpisodesWithMultipleGummi(conn);
        queryVillainEpisodes(conn);
        queryAverageEpisodesPerLocation(conn);
        queryGummiCreators(conn);
        queryCharactersWithoutRecipes(conn);
        queryMostActiveLocation(conn);
        queryRecipesWithEffect(conn);

        cout << endl << "Программа завершена успешно." << endl;
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }
    return 0;
}