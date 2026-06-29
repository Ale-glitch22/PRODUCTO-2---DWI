const https = require('https');

const valornum = 34345;
const xmlPayload = `<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/"><soap:Body><NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/"><ubiNum>${valornum}</ubiNum></NumberToWords></soap:Body></soap:Envelope>`;

const options = {
  hostname: 'www.dataaccess.com',
  path: '/webservicesserver/NumberConversion.wso',
  method: 'POST',
  headers: { 'Content-Type': 'text/xml; charset=utf-8' }
};

const req = https.request(options, (res) => {
  let data = '';
  res.on('data', (chunk) => { data += chunk; });
  res.on('end', () => {
    const match = data.match(/<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/);
    console.log(match ? "Resultado: " + match[1] : "No se encontró el resultado");
  });
});

req.write(xmlPayload);
req.end();