use std::collections::{HashMap, HashSet};
use std::fs;
use std::io;

fn count_squares(map_text: &str) -> usize {
    let mut points: Vec<(isize, isize)> = Vec::new();
    let mut lookup: HashSet<(isize, isize)> = HashSet::new();

    for (r, line) in map_text.lines().enumerate() {
        let line = line.trim_end_matches('\r');
        if line.is_empty() {
            continue;
        }
        for (c, b) in line.bytes().enumerate() {
            if b == b'#' {
                let p = (r as isize, c as isize);
                points.push(p);
                lookup.insert(p);
            }
        }
    }

    let n = points.len();
    let mut squares: HashSet<[(isize, isize); 4]> = HashSet::new();

    for i in 0..n {
        let (r1, c1) = points[i];
        for j in (i + 1)..n {
            let (r2, c2) = points[j];
            let dr = r2 - r1;
            let dc = c2 - c1;

            let candidates = [
                ((r1 - dc, c1 + dr), (r2 - dc, c2 + dr)),
                ((r1 + dc, c1 - dr), (r2 + dc, c2 - dr)),
            ];

            for (p3, p4) in candidates {
                if lookup.contains(&p3) && lookup.contains(&p4) {
                    let mut corners = [(r1, c1), (r2, c2), p3, p4];
                    corners.sort_unstable();
                    squares.insert(corners);
                }
            }
        }
    }
    squares.len()
}

fn main() -> io::Result<()> {
    let contents = fs::read_to_string("input.txt")?;
    println!("{}", count_squares(&contents));
    Ok(())
}
