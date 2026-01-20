use std::sync::{
    atomic::{AtomicBool, Ordering},
    Arc, Barrier, Condvar, Mutex,
};
use std::thread;
use std::time::Instant;

const NUM_THREADS: usize = 8;
const ITERATIONS: usize = 10;

fn random_ascii() -> char {
    use std::time::{SystemTime, UNIX_EPOCH};
    let now = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .unwrap()
        .as_nanos() as u64;
    let val = ((now ^ 0x517cc1b727220a95) >> 32) as u32;
    let ascii = 33 + (val % (127 - 33));
    ascii as u8 as char
}

fn test_mutex() -> f64 {
    let output = Arc::new(Mutex::new(String::new()));
    let start = Instant::now();

    let mut handles = Vec::with_capacity(NUM_THREADS);
    for _ in 0..NUM_THREADS {
        let output = Arc::clone(&output);
        handles.push(thread::spawn(move || {
            for _ in 0..ITERATIONS {
                let c = random_ascii();
                output.lock().unwrap().push(c);
            }
        }));
    }

    for h in handles {
        h.join().unwrap();
    }

    start.elapsed().as_secs_f64() * 1000.0
}

fn test_spinlock() -> f64 {
    let output = Arc::new(Mutex::new(String::new())); // хранилище
    let lock = Arc::new(AtomicBool::new(false));
    let start = Instant::now();

    let mut handles = Vec::with_capacity(NUM_THREADS);
    for _ in 0..NUM_THREADS {
        let output = Arc::clone(&output);
        let lock = Arc::clone(&lock);
        handles.push(thread::spawn(move || {
            for _ in 0..ITERATIONS {
                let c = random_ascii();
                while lock.compare_exchange_weak(false, true, Ordering::Acquire, Ordering::Relaxed).is_err() {
                    std::hint::spin_loop();
                }
                output.lock().unwrap().push(c);
                lock.store(false, Ordering::Release);
            }
        }));
    }

    for h in handles {
        h.join().unwrap();
    }

    start.elapsed().as_secs_f64() * 1000.0
}

fn test_spinwait() -> f64 {
    let output = Arc::new(Mutex::new(String::new()));
    let lock = Arc::new(AtomicBool::new(false));
    let start = Instant::now();

    let mut handles = Vec::with_capacity(NUM_THREADS);
    for _ in 0..NUM_THREADS {
        let output = Arc::clone(&output);
        let lock = Arc::clone(&lock);
        handles.push(thread::spawn(move || {
            for _ in 0..ITERATIONS {
                let c = random_ascii();
                loop {
                    if lock.compare_exchange_weak(false, true, Ordering::Acquire, Ordering::Relaxed).is_ok() {
                        break;
                    }
                    thread::yield_now(); 
                }
                output.lock().unwrap().push(c);
                lock.store(false, Ordering::Release);
            }
        }));
    }

    for h in handles {
        h.join().unwrap();
    }

    start.elapsed().as_secs_f64() * 1000.0
}

struct Semaphore {
    mutex: Mutex<i32>,
    cond: Condvar,
}

impl Semaphore {
    fn new(count: i32) -> Self {
        Self {
            mutex: Mutex::new(count),
            cond: Condvar::new(),
        }
    }

    fn acquire(&self) {
        let mut count = self.mutex.lock().unwrap();
        while *count <= 0 {
            count = self.cond.wait(count).unwrap();
        }
        *count -= 1;
    }

    fn release(&self) {
        let mut count = self.mutex.lock().unwrap();
        *count += 1;
        self.cond.notify_one();
    }
}

fn test_semaphore() -> f64 {
    let output = Arc::new(Mutex::new(String::new()));
    let sem = Arc::new(Semaphore::new(1)); // бинарный
    let start = Instant::now();

    let mut handles = Vec::with_capacity(NUM_THREADS);
    for _ in 0..NUM_THREADS {
        let output = Arc::clone(&output);
        let sem = Arc::clone(&sem);
        handles.push(thread::spawn(move || {
            for _ in 0..ITERATIONS {
                let c = random_ascii();
                sem.acquire();
                output.lock().unwrap().push(c);
                sem.release();
            }
        }));
    }

    for h in handles {
        h.join().unwrap();
    }

    start.elapsed().as_secs_f64() * 1000.0
}

fn test_barrier() -> f64 {
    let output = Arc::new(Mutex::new(String::new()));
    let barrier = Arc::new(Barrier::new(NUM_THREADS));
    let start = Instant::now();

    let mut handles = Vec::with_capacity(NUM_THREADS);
    for _ in 0..NUM_THREADS {
        let output = Arc::clone(&output);
        let barrier = Arc::clone(&barrier);
        handles.push(thread::spawn(move || {
            for _ in 0..ITERATIONS {
                let c = random_ascii();
                barrier.wait(); 
                output.lock().unwrap().push(c);
            }
        }));
    }

    for h in handles {
        h.join().unwrap();
    }

    start.elapsed().as_secs_f64() * 1000.0
}

fn main() {
    println!("=== Сравнение примитивов синхронизации (Rust, std only) ===");
    println!("Потоков: {}, итераций на поток: {}\n", NUM_THREADS, ITERATIONS);

    println!("Mutex (Monitor):    {:.3} мс", test_mutex());
    println!("SpinLock:           {:.3} мс", test_spinlock());
    println!("SpinWait:           {:.3} мс", test_spinwait());
    println!("Semaphore:          {:.3} мс", test_semaphore());
    println!("Barrier (фазовый):  {:.3} мс", test_barrier());

}