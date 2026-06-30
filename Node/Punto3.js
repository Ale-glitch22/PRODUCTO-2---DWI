const http = require('http');
const https = require('https');

// --- CONFIGURACIÓN ---
const VALORNUM = 456899;
// ---------------------

function peticion(options, data = null) {
    return new Promise((resolve, reject) => {
        const req = (options.hostname.includes('translate') ? https : https).request(options, (res) => {
            let respuesta = '';
            res.on('data', (c) => respuesta += c);
            res.on('end', () => resolve(respuesta));
        });
        req.on('error', (e) => reject(e));
        if (data) req.write(data);
        req.end();
    });
}

const server = http.createServer(async (req, res) => {
    // 1. SOAP
    const xml = `<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/"><soap:Body><NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/"><ubiNum>${VALORNUM}</ubiNum></NumberToWords></soap:Body></soap:Envelope>`;
    const resSoap = await peticion({
        hostname: 'www.dataaccess.com',
        path: '/webservicesserver/NumberConversion.wso',
        method: 'POST',
        headers: { 'Content-Type': 'text/xml' }
    }, xml);

    const ingles = (resSoap.match(/<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/) || [])[1] || "Error";

    // 2. Traducción
    const resTrad = await peticion({
        hostname: 'translate.googleapis.com',
        path: `/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=${encodeURIComponent(ingles)}`,
        method: 'GET'
    });

    const espanol = (resTrad.match(/\[\[\["(.*?)"/) || [])[1] || "Error";

    // 3. Respuesta HTML personalizada
    res.writeHead(200, { 'Content-Type': 'text/html; charset=utf-8' });
    res.end(`<h1>Resultado</h1><p>El número en letras es: <b>${espanol}</b></p>`);
});

server.listen(8080, () => {
    console.log("Servidor corriendo en http://localhost:8080/");
});