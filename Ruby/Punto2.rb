require 'json'

def obtener_resultado_via_curl(url, xml_data = nil)
  temp_file = "temp_soap.xml"
  
  if xml_data
    # Guardar XML para el POST
    File.write(temp_file, xml_data)
    comando = "curl.exe -s -X POST -H \"Content-Type: text/xml; charset=utf-8\" -d @#{temp_file} #{url}"
  else
    # GET simple para la API de traducción
    comando = "curl.exe -s \"#{url}\""
  end

  respuesta = `#{comando}`
  File.delete(temp_file) if File.exist?(temp_file)
  return respuesta
end

# --- EJECUCIÓN ---
numero = 45666
url_soap = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso"
xml = <<~XML
  <soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
    <soap:Body>
      <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/"><ubiNum>#{numero}</ubiNum></NumberToWords>
    </soap:Body>
  </soap:Envelope>
XML

# 1. Obtener Inglés
res_soap = obtener_resultado_via_curl(url_soap, xml)
if res_soap =~ /<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/
  ingles = $1
  puts "Inglés: #{ingles}"

  # 2. Traducir a Español
  texto_url = ingles.gsub(' ', '%20')
  url_trad = "https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=#{texto_url}"
  res_trad = obtener_resultado_via_curl(url_trad)
  
  if res_trad =~ /\[\[\["(.*?)"/
    puts "Español: #{$1}"
  end
else
  puts "Error: No se recibió respuesta del SOAP"
end