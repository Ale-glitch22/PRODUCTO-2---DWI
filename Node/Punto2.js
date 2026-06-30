const https = require('https');

const valornum = 34566;

// Función para hacer peticiones GET/POST
function peticion(options, data = null) {
    return new Promise((resolve, reject) => {
        const req = https.request(options, (res) => {
            let respuesta = '';
            res.on('data', (c) => respuesta += c);
            res.on('end', () => resolve(respuesta));
        });
        req.on('error', (e) => reject(e));
        if (data) req.write(data);
        req.end();
    });
}

async function procesar() {
    // 1. SOAP
    const xml = `<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/"><soap:Body><NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/"><ubiNum>${valornum}</ubiNum></NumberToWords></soap:Body></soap:Envelope>`;
    const resSoap = await peticion({
        hostname: 'www.dataaccess.com',
        path: '/webservicesserver/NumberConversion.wso',
        method: 'POST',
        headers: { 'Content-Type': 'text/xml' }
    }, xml);

    const match = resSoap.match(/<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/);
    if (!match) return console.log("Error en SOAP");

    const ingles = match[1];
    console.log("Inglés:", ingles);

    // 2. Traducción
    const textoCodificado = encodeURIComponent(ingles);
    const resTrad = await peticion({
        hostname: 'translate.googleapis.com',
        path: `/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=${textoCodificado}`,
        method: 'GET'
    });

    const matchTrad = resTrad.match(/\[\[\["(.*?)"/);
    console.log("Español:", matchTrad ? matchTrad[1] : "Error en traducción");
}

procesar();