use crate::bfs::Point;

#[derive(Clone, Copy, Debug)]
pub struct Cell {
    pub set_id: i32,
    pub right_wall: bool,
    pub bottom_wall: bool,
}

impl Default for Cell {
    fn default() -> Self {
        Self {
            set_id: -1,
            right_wall: true,
            bottom_wall: true,
        }
    }
}

#[derive(Debug)]
pub struct Maze {
    pub width: usize,
    pub height: usize,
    pub rows: Vec<Vec<Cell>>,
    pub path: Option<Vec<Point>>,
}