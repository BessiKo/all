mod maze;
mod eller;
mod bfs;
mod render;

use crate::{bfs::Point, eller::EllerStrategy, render::draw_maze};
use std::io::{self, Write};

#[macroquad::main("Ideal as you maze <3")]
async fn main() {
    print!("Введите ширину и высоту лабиринта (например, 10 10): ");
    io::stdout().flush().unwrap();

    let mut input = String::new();
    io::stdin().read_line(&mut input).unwrap();
    let dims: Vec<&str> = input.trim().split_whitespace().collect();
    if dims.len() != 2 {
        eprintln!("Нужно два числа!");
        return;
    }
    let w: usize = dims[0].parse().expect("Ширина должна быть числом");
    let h: usize = dims[1].parse().expect("Высота должна быть числом");

    if w == 0 || h == 0 || w > 50 || h > 50 {
        eprintln!("Некорректные размеры (1–50).");
        return;
    }

    let mut maze = EllerStrategy::generate(w, h);

    print!("Введите старт (x y): ");
    io::stdout().flush().unwrap();
    input.clear();
    io::stdin().read_line(&mut input).unwrap();
    let start: Vec<&str> = input.trim().split_whitespace().collect();
    let sx: usize = start[0].parse().expect("x — число");
    let sy: usize = start[1].parse().expect("y — число");

    print!("Введите финиш (x y): ");
    io::stdout().flush().unwrap();
    input.clear();
    io::stdin().read_line(&mut input).unwrap();
    let end: Vec<&str> = input.trim().split_whitespace().collect();
    let fx: usize = end[0].parse().expect("x — число");
    let fy: usize = end[1].parse().expect("y — число");

    if sx >= w || sy >= h || fx >= w || fy >= h {
        eprintln!("Координаты вне диапазона [0, {}] x [0, {}]", w - 1, h - 1);
        return;
    }

    let found = maze.find_path(Point { x: sx, y: sy }, Point { x: fx, y: fy });

    if found {
        println!("Путь найден. Открывается окно...");
    } else {
        println!("Путь не найден (в идеальном лабиринте это странно!). Окно всё равно откроется.");
    }

    draw_maze(&maze).await;
}