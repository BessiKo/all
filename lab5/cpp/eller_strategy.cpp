#include "eller_strategy.h"
#include "queue.h"
#include <cstdlib>

void EllerStrategy::generate(Maze& maze) const {
    // первая строку ячеек. Каждая ячейка получает set_id = x-координата
    Array<Cell>* firstRow = new Array<Cell>(maze.width);
    for (int x = 0; x < maze.width; ++x) {
        firstRow->head[x] = Cell();
        firstRow->head[x].set_id = x;
    }
    maze.rows.addToEnd(firstRow); // Добавляем строку в лабиринт

    int nextSetId = maze.width; // Следующий свободный ID для новых множеств

    // по строкам лабиринта
    for (int y = 0; y < maze.height; ++y) {

        // Обработка правых стен текущей строки
        // Проходим по всем ячейкам строки, кроме последней
        for (int x = 0; x < maze.width - 1; ++x) {
            Cell& cur = maze.rows.head[y]->head[x];
            Cell& right = maze.rows.head[y]->head[x + 1];

            // Если ячейки уже в одном множестве — стена обязательноы ставится (чтобы избежать
            // циклов)
            if (cur.set_id == right.set_id) {
                cur.right_wall = true;
            } else {
                // Иначе — случайно: соединить или нет
                if (rand() % 2 == 0) {
                    // Убираем правую стену и объединяем множества
                    cur.right_wall = false;
                    int old_id = right.set_id;
                    // Присваиваем всем ячейкам множества old_id новый cur.set_id
                    for (int i = 0; i < maze.width; ++i) {
                        if (maze.rows.head[y]->head[i].set_id == old_id) {
                            maze.rows.head[y]->head[i].set_id = cur.set_id;
                        }
                    }
                } else {
                    // Оставляем стену
                    cur.right_wall = true;
                }
            }
        }
        // Последняя ячейка в строке всегда имеет правую стену (граница лабиринта)
        maze.rows.head[y]->head[maze.width - 1].right_wall = true;

        // Завершение последней строки
        // На последней строке не создаём нижние стены и не добавляем новую строку
        if (y == maze.height - 1)
            break;

        // Подсчёт размеров множеств в текущей строке
        Array<int> setSize(maze.width);
        for (int x = 0; x < maze.width; ++x) {
            int id = maze.rows.head[y]->head[x].set_id;
            int cnt = 0;
            for (int i = 0; i < maze.width; ++i) {
                if (maze.rows.head[y]->head[i].set_id == id)
                    cnt++;
            }
            setSize.head[x] = cnt; // количество ячеек в том же множестве, что и ячейка x
        }

        // нижние стены
        // Для каждой ячейки решаем, оставить ли нижнюю стену
        for (int x = 0; x < maze.width; ++x) {
            if (setSize.head[x] == 1) {
                // Если ячейка одна в своём множестве — нижняя стена точно убирается
                maze.rows.head[y]->head[x].bottom_wall = false;
            } else {
                // Иначе — случайное решение
                maze.rows.head[y]->head[x].bottom_wall = (rand() % 2 == 0) ? false : true;
            }
        }

        // Гарантия связности — каждое множество должно иметь хотя бы один выход вниз
        for (int x = 0; x < maze.width; ++x) {
            int targetId = maze.rows.head[y]->head[x].set_id;
            bool hasExit = false;
            // Проверяем, есть ли в этом множестве хотя бы одна ячейка без нижней стены
            for (int i = 0; i < maze.width; ++i) {
                if (maze.rows.head[y]->head[i].set_id == targetId &&
                    !maze.rows.head[y]->head[i].bottom_wall) {
                    hasExit = true;
                    break;
                }
            }
            // Если выхода нет — создаём его в первой подходящей ячейке множества
            if (!hasExit) {
                for (int i = 0; i < maze.width; ++i) {
                    if (maze.rows.head[y]->head[i].set_id == targetId) {
                        maze.rows.head[y]->head[i].bottom_wall = false;
                        break;
                    }
                }
            }
        }

        // Создание следующей строки
        Array<Cell>* nextRow = new Array<Cell>(maze.width);
        for (int x = 0; x < maze.width; ++x) {
            nextRow->head[x] = Cell(); // Новая ячейка
            if (!maze.rows.head[y]->head[x].bottom_wall) {
                // Если нет нижней стены — ячейка ниже наследует множество текущей
                nextRow->head[x].set_id = maze.rows.head[y]->head[x].set_id;
            } else {
                // Иначе — пока не принадлежит ни одному множеству
                nextRow->head[x].set_id = -1;
            }
        }

        // Присваиваем уникальные ID всем новым ячейкам (set_id == -1)
        for (int x = 0; x < maze.width; ++x) {
            if (nextRow->head[x].set_id == -1) {
                nextRow->head[x].set_id = nextSetId++;
            }
        }
        maze.rows.addToEnd(nextRow); // Добавляем новую строку в лабиринт
    }

    // обработка последней строки
    int y = maze.height - 1;

    // Объединяем все оставшиеся множества горизонтально
    for (int x = 0; x < maze.width - 1; ++x) {
        if (maze.rows.head[y]->head[x].set_id != maze.rows.head[y]->head[x + 1].set_id) {
            // Убираем стену и объединяем множества
            maze.rows.head[y]->head[x].right_wall = false;
            int old_id = maze.rows.head[y]->head[x + 1].set_id;
            for (int i = 0; i < maze.width; ++i) {
                if (maze.rows.head[y]->head[i].set_id == old_id) {
                    maze.rows.head[y]->head[i].set_id = maze.rows.head[y]->head[x].set_id;
                }
            }
        }
    }

    // Все ячейки последней строки получают нижнюю стену (граница лабиринта)
    for (int x = 0; x < maze.width; ++x) {
        maze.rows.head[maze.height - 1]->head[x].bottom_wall = true;
    }
}