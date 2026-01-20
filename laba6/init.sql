DROP TABLE IF EXISTS episode_characters;
DROP TABLE IF EXISTS gummi_juice_usage;
DROP TABLE IF EXISTS artifacts;
DROP TABLE IF EXISTS recipes;
DROP TABLE IF EXISTS episodes;
DROP TABLE IF EXISTS characters;
DROP TABLE IF EXISTS locations;

-- 1. Таблица: Локации
CREATE TABLE locations (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL UNIQUE,
    description TEXT
);

-- 2. Таблица: Персонажи
CREATE TABLE characters (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL UNIQUE,
    species VARCHAR(50),
    alignment VARCHAR(20),
    clan_or_group VARCHAR(50)
);

-- 3. Таблица: Эпизоды
CREATE TABLE episodes (
    id SERIAL PRIMARY KEY,
    title VARCHAR(150) NOT NULL,
    season INT NOT NULL CHECK (season >= 1),
    episode_number INT NOT NULL CHECK (episode_number >= 1),
    air_date DATE,
    location_id INT REFERENCES locations(id) ON DELETE SET NULL
);

-- 4. Связующая таблица: Участие персонажей в эпизодах (многие-ко-многим)
CREATE TABLE episode_characters (
    episode_id INT REFERENCES episodes(id) ON DELETE CASCADE,
    character_id INT REFERENCES characters(id) ON DELETE CASCADE,
    PRIMARY KEY (episode_id, character_id)
);

-- 5. Таблица: Артефакты
CREATE TABLE artifacts (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    owner_id INT REFERENCES characters(id) ON DELETE SET NULL,
    description TEXT
);

-- 6. Таблица: Рецепты
CREATE TABLE recipes (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    ingredients TEXT NOT NULL,
    effect TEXT,
    creator_id INT REFERENCES characters(id) ON DELETE SET NULL
);

-- Вставка начальных данных (локации)
INSERT INTO locations (name, description) VALUES
('Долина Гамми', 'Тайное убежище мишек Гамми под землёй.'),
('Замок Данвин', 'Резиденция короля Грегора и его двора.'),
('Замок Дрэкмор', 'Темный замок герцога Игторна, населённый гоблинами.');

-- Вставка персонажей
INSERT INTO characters (name, species, alignment, clan_or_group) VALUES
('Колдун Гамми', 'Гамми', 'Добро', 'Мишки Гамми'),
('Ворчун Гамми', 'Гамми', 'Добро', 'Мишки Гамми'),
('Бабушка Гамми', 'Гамми', 'Добро', 'Мишки Гамми'),
('Герцог Игторн', 'Человек', 'Зло', 'Замок Дрэкмор'),
('Подлиза', 'Гоблин', 'Нейтралитет', 'Замок Дрэкмор'),
('Кевин', 'Человек', 'Добро', 'Королевство Данвин');

-- Вставка эпизодов
INSERT INTO episodes (title, season, episode_number, air_date, location_id) VALUES
('Новое начало', 1, 1, '1985-09-14', (SELECT id FROM locations WHERE name = 'Замок Данвин')),
('Секрет сока Гамми', 1, 14, '1985-11-23', (SELECT id FROM locations WHERE name = 'Долина Гамми')),
('Подлиза-завоеватель', 6, 5, '1990-09-19', (SELECT id FROM locations WHERE name = 'Замок Дрэкмор')),
('Рыцари ордена «Гаммадун»', 3, 12, '1987-12-05', (SELECT id FROM locations WHERE name = 'Замок Данвин'));

-- Связи персонажей и эпизодов
INSERT INTO episode_characters (episode_id, character_id) VALUES
((SELECT id FROM episodes WHERE title = 'Новое начало'), (SELECT id FROM characters WHERE name = 'Колдун Гамми')),
((SELECT id FROM episodes WHERE title = 'Новое начало'), (SELECT id FROM characters WHERE name = 'Кевин')),
((SELECT id FROM episodes WHERE title = 'Секрет сока Гамми'), (SELECT id FROM characters WHERE name = 'Колдун Гамми')),
((SELECT id FROM episodes WHERE title = 'Секрет сока Гамми'), (SELECT id FROM characters WHERE name = 'Ворчун Гамми')),
((SELECT id FROM episodes WHERE title = 'Секрет сока Гамми'), (SELECT id FROM characters WHERE name = 'Бабушка Гамми')),
((SELECT id FROM episodes WHERE title = 'Секрет сока Гамми'), (SELECT id FROM characters WHERE name = 'Герцог Игторн')),
((SELECT id FROM episodes WHERE title = 'Секрет сока Гамми'), (SELECT id FROM characters WHERE name = 'Подлиза')),
((SELECT id FROM episodes WHERE title = 'Подлиза-завоеватель'), (SELECT id FROM characters WHERE name = 'Подлиза')),
((SELECT id FROM episodes WHERE title = 'Рыцари ордена «Гаммадун»'), (SELECT id FROM characters WHERE name = 'Ворчун Гамми'));

-- Артефакты
INSERT INTO artifacts (name, owner_id, description) VALUES
('Великая Книга Гамми', (SELECT id FROM characters WHERE name = 'Колдун Гамми'), 'Содержит заклинания, историю и традиции Гамми.'),
('Котелок Бабушки', (SELECT id FROM characters WHERE name = 'Бабушка Гамми'), 'Используется для варки волшебного сока Гамми.'),
('Корона Игторна', (SELECT id FROM characters WHERE name = 'Герцог Игторн'), 'Символ власти над замком Дрэкмор.');

-- Рецепты
INSERT INTO recipes (name, ingredients, effect, creator_id) VALUES
('Классический сок Гамми', 'Ягоды Гамми, вода, мёд', 'Суперпрыжки', (SELECT id FROM characters WHERE name = 'Бабушка Гамми')),
('Гоблинский коктейль', 'Сок Гамми, уголь, лягушачьи лапки', 'Нестабильная мутация', (SELECT id FROM characters WHERE name = 'Герцог Игторн')),
('Целебный отвар Колдуна', 'Малина, мята, корень алтея', 'Восстановление здоровья', (SELECT id FROM characters WHERE name = 'Колдун Гамми'));