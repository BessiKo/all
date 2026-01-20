use std::io::{self, Write};

struct Queue {
    items: Vec<String>,
}

impl Queue {
    fn new() -> Self {
        Queue { items: Vec::new() }
    }

    fn push(&mut self, item: String) {
        self.items.push(item);
    }

    fn print(&self) {
        for item in &self.items {
            println!("{}", item);
        }
        println!();
    }
}

fn can_execute_process(need_row: &[i32], work: &[i32]) -> bool {
    need_row.iter().zip(work.iter()).all(|(&need, &avail)| need <= avail)
}

fn main() {
    println!("Введите количество процессов: ");
    let p = read_usize();

    println!("Введите количество типов ресурсов: ");
    let r = read_usize();

    let mut allocation = vec![vec![0; r]; p];
    let mut maximum = vec![vec![0; r]; p];
    let mut need = vec![vec![0; r]; p];

    println!("Введите матрицу выделенных ресурсов (Allocation):");
    for i in 0..p {
        print!("Процесс P{}: ", i);
        io::stdout().flush().unwrap();
        read_vector(&mut allocation[i]);
    }

    println!("Введите матрицу максимальных требований (Max):");
    for i in 0..p {
        print!("Процесс P{}: ", i);
        io::stdout().flush().unwrap();
        read_vector(&mut maximum[i]);
        for j in 0..r {
            need[i][j] = maximum[i][j] - allocation[i][j];
        }
    }

    let mut available = vec![0; r];
    print!("Введите вектор доступных ресурсов (Available): ");
    io::stdout().flush().unwrap();
    read_vector(&mut available);

    let mut finish = vec![false; p];
    let mut work = available.clone();
    let mut safe_seq = Queue::new();

    let mut count = 0;
    while count < p {
        let mut found = false;
        for i in 0..p {
            if !finish[i] && can_execute_process(&need[i], &work) {
                for j in 0..r {
                    work[j] += allocation[i][j];
                }
                safe_seq.push(format!("P{}", i));
                finish[i] = true;
                found = true;
                count += 1;
                break; 
            }
        }
        if !found {
            println!("\nСистема НЕ находится в безопасном состоянии! Возможна взаимоблокировка.");
            return;
        }
    }

    println!("\nСистема находится в безопасном состоянии.");
    println!("Последовательность выполнения процессов:");
    safe_seq.print();
}

fn read_usize() -> usize {
    let mut input = String::new();
    io::stdin().read_line(&mut input).expect("Не удалось прочитать строку");
    input.trim().parse().expect("Ожидалось целое число")
}

fn read_vector(vec: &mut [i32]) {
    let mut input = String::new();
    io::stdin().read_line(&mut input).expect("Не удалось прочитать строку");
    let numbers: Vec<i32> = input
        .split_whitespace()
        .map(|s| s.parse().expect("Ожидалось целое число"))
        .collect();
    if numbers.len() != vec.len() {
        panic!("Неверное количество чисел");
    }
    vec.copy_from_slice(&numbers);
}