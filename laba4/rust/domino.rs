use std::sync::{Arc, Mutex};
use std::thread;
use std::time::Instant;

#[derive(Debug, Clone, Copy, PartialEq, Eq)]
struct Domino {
    left: u8,
    right: u8,
}

impl Domino {
    fn new(a: u8, b: u8) -> Self {
        if a <= b {
            Domino { left: a, right: b }
        } else {
            Domino { left: b, right: a }
        }
    }
}

impl std::fmt::Display for Domino {
    fn fmt(&self, f: &mut std::fmt::Formatter<'_>) -> std::fmt::Result {
        write!(f, "({}, {})", self.left, self.right)
    }
}

fn generate_full_set() -> Vec<Domino> {
    let mut full = Vec::with_capacity(28);
    for i in 0..=6 {
        for j in i..=6 {
            full.push(Domino::new(i, j));
        }
    }
    full
}

fn find_missing_sequential(input: &[Domino]) -> Vec<Domino> {
    let full = generate_full_set();
    full.into_iter()
        .filter(|domino| !input.contains(domino))
        .collect()
}

fn find_missing_parallel(input: &[Domino]) -> Vec<Domino> {
    let full = generate_full_set();
    let result = Arc::new(Mutex::new(Vec::new()));
    let input_arc = Arc::new(input.to_vec());

    const MAX_THREADS: usize = 4;
    let num_threads = full.len().min(MAX_THREADS);
    if num_threads == 0 {
        return vec![];
    }

    let chunk_size = (full.len() + num_threads - 1) / num_threads; // ceil division
    let mut handles = vec![];

    for t in 0..num_threads {
        let start = t * chunk_size;
        let end = (start + chunk_size).min(full.len());
        let chunk = full[start..end].to_vec();
        let result_clone = Arc::clone(&result);
        let input_clone = Arc::clone(&input_arc);

        let handle = thread::spawn(move || {
            let mut local_missing = Vec::new();
            for domino in chunk {
                if !input_clone.contains(&domino) {
                    local_missing.push(domino);
                }
            }
            result_clone.lock().unwrap().extend(local_missing);
        });

        handles.push(handle);
    }

    for handle in handles {
        handle.join().unwrap();
    }

    Arc::try_unwrap(result).unwrap().into_inner().unwrap()
}

fn main() {
    let input = vec![
        Domino::new(1, 6),
        Domino::new(2, 3),
    ];

    println!("Входной набор: {}", format_dominoes(&input));

    let now = Instant::now();
    let missing_seq = find_missing_sequential(&input);
    let time_seq = now.elapsed().as_micros();

    let now = Instant::now();
    let missing_par = find_missing_parallel(&input);
    let time_par = now.elapsed().as_micros();

    println!("Однопоточно ({} мкс): {}", time_seq, format_dominoes(&missing_seq));
    println!("Многопоточно ({} мкс): {}", time_par, format_dominoes(&missing_par));
}

fn format_dominoes(dominoes: &[Domino]) -> String {
    dominoes
        .iter()
        .map(|d| format!("{}", d))
        .collect::<Vec<_>>()
        .join(",")
}