use reqwest::blocking::Client;

// AQUÍ defines el número que quieras procesar
const NUMERO_A_PROCESAR: i32 = 4566;

fn main() -> Result<(), Box<dyn std::error::Error>> {
    println!("Procesando el número {} en Rust...\n", NUMERO_A_PROCESAR);

    // 1. Inicializamos el cliente HTTP
    let client = Client::new();
    let url = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso";

    // 2. Construimos el XML dinámicamente con el macro 'format!'
    let soap_xml = format!(
        r#"<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
            <soap:Body>
                <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
                    <ubiNum>{}</ubiNum>
                </NumberToWords>
            </soap:Body>
        </soap:Envelope>"#,
        NUMERO_A_PROCESAR
    );

    // 3. Enviamos la petición POST con sus encabezados
    let response = client.post(url)
        .header("Content-Type", "text/xml; charset=utf-8")
        .body(soap_xml)
        .send()?;

    // 4. Leemos la respuesta como texto
    let texto_respuesta = response.text()?;

    // 5. FILTRADO PARA OBTENER SOLO EL RESULTADO (Parseo)
    let tag_start = "<m:NumberToWordsResult>";
    let tag_end = "</m:NumberToWordsResult>";

    if let (Some(start_pos), Some(end_pos)) = (texto_respuesta.find(tag_start), texto_respuesta.find(tag_end)) {
        // Cortamos exactamente el texto que está entre las etiquetas
        let inicio_real = start_pos + tag_start.len();
        let resultado = &texto_respuesta[inicio_real..end_pos];
        
        println!("Resultado SOAP (Inglés): {}", resultado);
    } else {
        println!("No se pudo extraer el resultado del XML.");
    }

    Ok(())
}