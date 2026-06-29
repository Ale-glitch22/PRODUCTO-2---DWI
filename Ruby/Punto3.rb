require 'webrick'
require 'json'

# --- CONFIGURACIÓN ---
VALORNUM = 343466
# ---------------------

def procesar_numero(valor)
  # SOAP vía curl
  nombre_temp = "temp_soap.xml"
  xml = <<~XML
    <soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
      <soap:Body>
        <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/"><ubiNum>#{valor}</ubiNum></NumberToWords>
      </soap:Body>
    </soap:Envelope>
  XML
  File.write(nombre_temp, xml)
  
  res_soap = `curl.exe -s -X POST -H "Content-Type: text/xml; charset=utf-8" -d @#{nombre_temp} https://www.dataaccess.com/webservicesserver/NumberConversion.wso`
  File.delete(nombre_temp)
  
  ingles = (res_soap =~ /<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/) ? $1 : "Error"
  
  # Traducción vía curl
  texto_url = ingles.gsub(' ', '%20')
  res_trad = `curl.exe -s "https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=#{texto_url}"`
  espanol = (res_trad =~ /\[\[\["(.*?)"/) ? $1 : "Error"
  
  return { ingles: ingles, espanol: espanol }
end

# --- Servidor Web ---
server = WEBrick::HTTPServer.new(Port: 8080)

server.mount_proc '/' do |req, res|
  resultado = procesar_numero(VALORNUM)
  
  res.status = 200
  res['Content-Type'] = 'text/html; charset=utf-8'
  res.body = "<h1>Resultado</h1><p>El número en letras es: <b>#{resultado[:espanol]}</b></p>"
end

puts "Servidor corriendo en http://localhost:8080/"
trap('INT') { server.shutdown }
server.start