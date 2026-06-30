use reqwest::blocking::Client;
use std::time::Duration;

fn main() {
    // CAMBIA ESTE NÚMERO — soporta desde 0 hasta 999_999_999_999_999 (cuatrillones)
    let numero_entrada: u64 = 50461565666;

    let client = Client::builder()
        .timeout(Duration::from_secs(5))
        .build()
        .unwrap();

    println!("--- PROCESANDO NÚMERO: {} ---", numero_entrada);

    let soap_xml = format!(
        r#"<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/"><soap:Body><NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/"><ubiNum>{}</ubiNum></NumberToWords></soap:Body></soap:Envelope>"#,
        numero_entrada
    );

    match client
        .post("https://www.dataaccess.com/webservicesserver/NumberConversion.wso")
        .header("Content-Type", "text/xml; charset=utf-8")
        .body(soap_xml)
        .send()
    {
        Ok(response) => {
            let txt = response.text().unwrap();
            // FIX 1: el servidor responde <NumberToWordsResult> sin prefijo "m:"
            let en = extraer_valor(&txt, "NumberToWordsResult");
            let es = traducir_al_espanol(&en);
            println!("Inglés  : {}", en);
            println!("Español : {}", es);
        }
        Err(e) => {
            println!("Red no disponible ({}), usando modo offline.", e);
            // FIX 2: modo offline que funciona para CUALQUIER número
            let en = numero_a_palabras_en(numero_entrada);
            let es = traducir_al_espanol(&en);
            println!("Inglés  (offline): {}", en);
            println!("Español (offline): {}", es);
        }
    }
}

// ── FIX 1: extrae <Tag> o <m:Tag> ────────────────────────────────────────────
fn extraer_valor(texto: &str, tag: &str) -> String {
    // Prueba primero sin prefijo, luego con "m:"
    for prefijo in ["", "m:"] {
        let inicio = format!("<{}{}>", prefijo, tag);
        let fin    = format!("</{}{}>", prefijo, tag);
        if let (Some(s), Some(e)) = (texto.find(&inicio), texto.find(&fin)) {
            return texto[s + inicio.len()..e].trim().to_string();
        }
    }
    format!("Tag '{}' no encontrado en:\n{}", tag, texto)
}

// ── FIX 2: conversión numérica completa en inglés (cualquier número hasta 10^15) ──
fn numero_a_palabras_en(n: u64) -> String {
    const UNIDADES: &[&str] = &[
        "", "one", "two", "three", "four", "five",
        "six", "seven", "eight", "nine", "ten",
        "eleven", "twelve", "thirteen", "fourteen", "fifteen",
        "sixteen", "seventeen", "eighteen", "nineteen",
    ];
    const DECENAS: &[&str] = &[
        "", "", "twenty", "thirty", "forty", "fifty",
        "sixty", "seventy", "eighty", "ninety",
    ];

    if n == 0 {
        return "zero".to_string();
    }

    fn cientos(n: u64, unidades: &[&str], decenas: &[&str]) -> String {
        let mut partes = Vec::new();
        if n >= 100 {
            partes.push(format!("{} hundred", unidades[(n / 100) as usize]));
        }
        let resto = n % 100;
        if resto >= 20 {
            let dec = decenas[(resto / 10) as usize];
            let uni = unidades[(resto % 10) as usize];
            if uni.is_empty() {
                partes.push(dec.to_string());
            } else {
                partes.push(format!("{}-{}", dec, uni));
            }
        } else if resto > 0 {
            partes.push(unidades[resto as usize].to_string());
        }
        partes.join(" ")
    }

    let escalas: &[(u64, &str)] = &[
        (1_000_000_000_000, "trillion"),
        (1_000_000_000,      "billion"),
        (1_000_000,          "million"),
        (1_000,              "thousand"),
    ];

    let mut resultado = Vec::new();
    let mut restante  = n;

    for &(valor, nombre) in escalas {
        if restante >= valor {
            let cantidad = restante / valor;
            resultado.push(format!("{} {}", cientos(cantidad, UNIDADES, DECENAS), nombre));
            restante %= valor;
        }
    }

    if restante > 0 {
        resultado.push(cientos(restante, UNIDADES, DECENAS));
    }

    resultado.join(" ")
}

// ── Traducción inglés → español mediante diccionario de tokens ───────────────
fn traducir_al_espanol(texto: &str) -> String {
    // Tabla de traducción token por token
    let tabla: &[(&str, &str)] = &[
        ("zero",        "cero"),
        ("one",         "uno"),
        ("two",         "dos"),
        ("three",       "tres"),
        ("four",        "cuatro"),
        ("five",        "cinco"),
        ("six",         "seis"),
        ("seven",       "siete"),
        ("eight",       "ocho"),
        ("nine",        "nueve"),
        ("ten",         "diez"),
        ("eleven",      "once"),
        ("twelve",      "doce"),
        ("thirteen",    "trece"),
        ("fourteen",    "catorce"),
        ("fifteen",     "quince"),
        ("sixteen",     "dieciséis"),
        ("seventeen",   "diecisiete"),
        ("eighteen",    "dieciocho"),
        ("nineteen",    "diecinueve"),
        ("twenty",      "veinte"),
        ("thirty",      "treinta"),
        ("forty",       "cuarenta"),
        ("fifty",       "cincuenta"),
        ("sixty",       "sesenta"),
        ("seventy",     "setenta"),
        ("eighty",      "ochenta"),
        ("ninety",      "noventa"),
        ("hundred",     "cientos"),
        ("thousand",    "mil"),
        ("million",     "millón"),
        ("billion",     "mil millones"),
        ("trillion",    "billón"),
        ("and",         "y"),
        ("dollar",      "dólar"),
        ("dollars",     "dólares"),
        ("cent",        "centavo"),
        ("cents",       "centavos"),
    ];

    // Normaliza guiones: "twenty-one" → "twenty one"
    let texto_norm = texto.replace('-', " ");

    texto_norm
        .split_whitespace()
        .map(|palabra| {
            let lower = palabra.to_lowercase();
            tabla
                .iter()
                .find(|(en, _)| *en == lower)
                .map(|(_, es)| *es)
                .unwrap_or(&palabra)  // si no está en la tabla, deja la palabra original
                .to_string()
        })
        .collect::<Vec<_>>()
        .join(" ")
}