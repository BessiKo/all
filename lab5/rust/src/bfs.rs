use crate::maze::Maze;

#[derive(Clone, Copy, Debug, PartialEq, Eq, Hash)]
pub struct Point {
    pub x: usize,
    pub y: usize,
}

use std::collections::VecDeque;

impl Maze {
    pub fn find_path(&mut self, start: Point, end: Point) -> bool {
        if start.x >= self.width || start.y >= self.height || end.x >= self.width || end.y >= self.height {
            return false;
        }

        let mut visited = vec![vec![false; self.width]; self.height];
        let mut parent = vec![vec![None; self.width]; self.height];
        let mut queue = VecDeque::new();
        queue.push_back(start);
        visited[start.y][start.x] = true;

        let dx = [0, 0, -1, 1];
        let dy = [-1, 1, 0, 0];

        while let Some(cur) = queue.pop_front() {
            if cur == end {
                let mut path = Vec::new();
                let mut p = Some(cur);
                while let Some(pt) = p {
                    path.push(pt);
                    p = parent[pt.y][pt.x];
                }
                path.reverse();
                self.path = Some(path.into_iter().map(|p| Point { x: p.x, y: p.y }).collect());
                return true;
            }

            for dir in 0..4 {
                let nx = cur.x as i32 + dx[dir];
                let ny = cur.y as i32 + dy[dir];
                if nx < 0 || ny < 0 || nx >= self.width as i32 || ny >= self.height as i32 {
                    continue;
                }
                let nx = nx as usize;
                let ny = ny as usize;
                if visited[ny][nx] {
                    continue;
                }

                let passable = match dir {
                    0 => !self.rows[ny][nx].bottom_wall,       
                    1 => !self.rows[cur.y][cur.x].bottom_wall, 
                    2 => !self.rows[ny][nx].right_wall,       
                    3 => !self.rows[cur.y][cur.x].right_wall,  
                    _ => unreachable!(),
                };

                if passable {
                    visited[ny][nx] = true;
                    parent[ny][nx] = Some(cur);
                    queue.push_back(Point { x: nx, y: ny });
                }
            }
        }
        false
    }
}