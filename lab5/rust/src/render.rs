use crate::{maze::Maze};
use macroquad::prelude::*;

const MIN_CELL_SIZE: f32 = 6.0;

pub async fn draw_maze(maze: &Maze) {
    let window_width = screen_width();
    let window_height = screen_height();

    let cell_size = (window_width / maze.width as f32)
        .min(window_height / maze.height as f32)
        .max(MIN_CELL_SIZE);

    let maze_width_px = maze.width as f32 * cell_size;
    let maze_height_px = maze.height as f32 * cell_size;

    let offset_x = (window_width - maze_width_px) / 2.0;
    let offset_y = (window_height - maze_height_px) / 2.0;

    loop {
        clear_background(WHITE);

        for y in 0..maze.height {
            for x in 0..maze.width {
                let left = offset_x + x as f32 * cell_size;
                let top = offset_y + y as f32 * cell_size;
                let cell = &maze.rows[y][x];

                if cell.right_wall {
                    draw_rectangle(
                        left + cell_size - 2.0,
                        top,
                        2.0,
                        cell_size,
                        BLACK,
                    );
                }
                if cell.bottom_wall {
                    draw_rectangle(
                        left,
                        top + cell_size - 2.0,
                        cell_size,
                        2.0,
                        BLACK,
                    );
                }
            }
        }

        // Outer borders
        draw_rectangle(offset_x, offset_y, 2.0, maze_height_px, BLACK);
        draw_rectangle(offset_x, offset_y, maze_width_px, 2.0, BLACK);
        draw_rectangle(offset_x + maze_width_px - 2.0, offset_y, 2.0, maze_height_px, BLACK);
        draw_rectangle(offset_x, offset_y + maze_height_px - 2.0, maze_width_px, 2.0, BLACK);

        // Draw path
        if let Some(path) = &maze.path {
            let path_radius = (cell_size / 6.0).max(2.0);
            let step = (cell_size / 8.0).max(1.0);

            for window in path.windows(2) {
                let p1 = window[0];
                let p2 = window[1];
                let x1 = offset_x + p1.x as f32 * cell_size + cell_size / 2.0;
                let y1 = offset_y + p1.y as f32 * cell_size + cell_size / 2.0;
                let x2 = offset_x + p2.x as f32 * cell_size + cell_size / 2.0;
                let y2 = offset_y + p2.y as f32 * cell_size + cell_size / 2.0;

                let dx = x2 - x1;
                let dy = y2 - y1;
                let len = (dx * dx + dy * dy).sqrt();
                if len < 1e-5 {
                    continue;
                }

                let steps = (len / step) as usize + 1;
                for s in 0..=steps {
                    let t = s as f32 / steps as f32;
                    let px = x1 + t * dx;
                    let py = y1 + t * dy;
                    draw_circle(px, py, path_radius, Color::from_rgba(30, 144, 255, 255));
                }
            }

            // Start and end markers
            if !path.is_empty() {
                let start = path[0];
                let end = path[path.len() - 1];
                let cx = offset_x + start.x as f32 * cell_size + cell_size / 2.0;
                let cy = offset_y + start.y as f32 * cell_size + cell_size / 2.0;
                draw_circle(cx, cy, path_radius + 2.0, RED);

                let cx = offset_x + end.x as f32 * cell_size + cell_size / 2.0;
                let cy = offset_y + end.y as f32 * cell_size + cell_size / 2.0;
                draw_circle(cx, cy, path_radius + 2.0, GREEN);
            }
        }

        next_frame().await;

        if is_key_pressed(KeyCode::Escape) || is_key_pressed(KeyCode::Q) {
            break;
        }
    }
}