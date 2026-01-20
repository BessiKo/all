use crate::maze::{Cell, Maze};

pub struct EllerStrategy;

impl EllerStrategy {
    pub fn generate(width: usize, height: usize) -> Maze {
        let mut rows = Vec::with_capacity(height);
        let mut first_row = Vec::with_capacity(width);
        for x in 0..width {
            first_row.push(Cell {
                set_id: x as i32,
                ..Default::default()
            });
        }
        rows.push(first_row);

        let mut next_set_id = width as i32;
        let mut rng = rand::thread_rng();

        for y in 0..height {
            for x in 0..width - 1 {
                let cur_id = rows[y][x].set_id;
                let right_id = rows[y][x + 1].set_id;
                if cur_id != right_id && rand::Rng::gen::<bool>(&mut rng) {
                    let old_id = right_id;
                    rows[y][x].right_wall = false;
                    for cell in &mut rows[y] {
                        if cell.set_id == old_id {
                            cell.set_id = cur_id;
                        }
                    }
                } else {
                    rows[y][x].right_wall = true;
                }
            }
            rows[y][width - 1].right_wall = true;

            if y == height - 1 {
                break;
            }

            let mut set_sizes = vec![0; width];
            for x in 0..width {
                let id = rows[y][x].set_id;
                for i in 0..width {
                    if rows[y][i].set_id == id {
                        set_sizes[x] += 1;
                    }
                }
            }

            for x in 0..width {
                if set_sizes[x] == 1 {
                    rows[y][x].bottom_wall = false;
                } else {
                    rows[y][x].bottom_wall = !rand::Rng::gen::<bool>(&mut rng);
                }
            }

            let mut set_has_exit = std::collections::HashMap::new();
            for x in 0..width {
                let id = rows[y][x].set_id;
                if !rows[y][x].bottom_wall {
                    set_has_exit.insert(id, true);
                }
            }
            for x in 0..width {
                let id = rows[y][x].set_id;
                if !*set_has_exit.get(&id).unwrap_or(&false) {
                    rows[y][x].bottom_wall = false;
                    set_has_exit.insert(id, true);
                }
            }

            let mut next_row = Vec::with_capacity(width);
            for x in 0..width {
                if !rows[y][x].bottom_wall {
                    next_row.push(Cell {
                        set_id: rows[y][x].set_id,
                        ..Default::default()
                    });
                } else {
                    next_row.push(Cell {
                        set_id: -1,
                        ..Default::default()
                    });
                }
            }
            for x in 0..width {
                if next_row[x].set_id == -1 {
                    next_row[x].set_id = next_set_id;
                    next_set_id += 1;
                }
            }
            rows.push(next_row);
        }

        let y = height - 1;
        for x in 0..width - 1 {
            if rows[y][x].set_id != rows[y][x + 1].set_id {
                rows[y][x].right_wall = false;
                let old_id = rows[y][x + 1].set_id;
                let new_id = rows[y][x].set_id;
                for cell in &mut rows[y] {
                    if cell.set_id == old_id {
                        cell.set_id = new_id;
                    }
                }
            }
        }

        Maze {
            width,
            height,
            rows,
            path: None,
        }
    }
}