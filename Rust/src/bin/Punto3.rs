use std::io::{Read, Write};
use std::net::{TcpListener, TcpStream};

fn main() {
    let listener = TcpListener::bind("127.0.0.1:3000").expect("No se pudo enlazar el puerto");
    println!("Servidor listo: http://localhost:3000/?n=5904590493");

    for stream in listener.incoming() {
        if let Ok(stream) = stream {
            handle_client(stream);
        }
    }
}

fn handle_client(mut stream: TcpStream) {
    let mut buffer = [0; 1024];
    if stream.read(&mut buffer).is_err() { return; }
    
    let request = String::from_utf8_lossy(&buffer);
    
    // Extraemos el valor de 'n'. Soporta números gigantescos (i64).
    let n = request.split("n=")
        .nth(1)
        .and_then(|s| s.split_whitespace().next())
        .and_then(|s| s.parse::<i64>().ok())
        .unwrap_or(0);

    let respuesta = format!(
        "HTTP/1.1 200 OK\r\nContent-Type: text/plain; charset=utf-8\r\n\r\nEl numero {} es:\n\n{}",
        n, convertir_a_letras(n)
    );
    let _ = stream.write_all(respuesta.as_bytes());
}

// Lógica recursiva avanzada para números gigantes
fn convertir_a_letras(n: i64) -> String {
    if n == 0 { return "cero".to_string(); }
    if n < 0 { return format!("menos {}", convertir_a_letras(n.abs())); }
    
    let unidades = ["", "uno", "dos", "tres", "cuatro", "cinco", "seis", "siete", "ocho", "nueve", "diez", "once", "doce", "trece", "catorce", "quince", "dieciséis", "diecisiete", "dieciocho", "diecinueve"];
    let decenas = ["", "diez", "veinte", "treinta", "cuarenta", "cincuenta", "sesenta", "setenta", "ochenta", "noventa"];
    let centenas = ["", "ciento", "doscientos", "trescientos", "cuatrocientos", "quinientos", "seiscientos", "setecientos", "ochocientos", "novecientos"];

    if n < 20 { return unidades[n as usize].to_string(); }
    if n < 100 {
        let (d, u) = ((n / 10) as usize, (n % 10) as usize);
        if n == 20 { return "veinte".to_string(); }
        if d == 2 { return format!("veinti{}", unidades[u]); }
        return if u == 0 { decenas[d].to_string() } else { format!("{} y {}", decenas[d], unidades[u]) };
    }
    if n < 1000 {
        let (c, r) = ((n / 100) as usize, (n % 100) as i64);
        if n == 100 { return "cien".to_string(); }
        let cent = centenas[c].to_string();
        return if r == 0 { cent } else { format!("{} {}", cent, convertir_a_letras(r)) };
    }
    if n < 1000000 { // Hasta los miles
        let (m, r) = (n / 1000, n % 1000);
        let mil = if m == 1 { "mil".to_string() } else { format!("{} mil", convertir_a_letras(m)) };
        return if r == 0 { mil } else { format!("{} {}", mil, convertir_a_letras(r)) };
    }
    if n < 1000000000000 { // Hasta los miles de millones (Billón americano, millardo europeo)
        let (m, r) = (n / 1000000, n % 1000000);
        let millon = if m == 1 { "un millón".to_string() } else { format!("{} millones", convertir_a_letras(m)) };
        return if r == 0 { millon } else { format!("{} {}", millon, convertir_a_letras(r)) };
    }
    if n < 1000000000000000000 { // Hasta los trillones
        let (b, r) = (n / 1000000000000, n % 1000000000000);
        let billon = if b == 1 { "un billón".to_string() } else { format!("{} billones", convertir_a_letras(b)) };
        return if r == 0 { billon } else { format!("{} {}", billon, convertir_a_letras(r)) };
    }
    
    "El número excede la capacidad de cálculo (trillones)".to_string()
}