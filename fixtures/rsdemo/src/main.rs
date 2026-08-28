fn main() {
    let pid = unsafe { libc::getpid() };
    println!("Rust ok: arch={} ptr={}B pid_via_libc={}",
        std::env::consts::ARCH, std::mem::size_of::<usize>(), pid);
    let s: u64 = (1..=1000u64).sum();
    println!("Rust sum={}", s);
}
