# 1. Definir la URL
url = "https://www.dataaccess.com/webservicesserver/NumberConversion.wso"

# 2. Construir el cuerpo XML
cuerpo_xml = <<~XML
  <?xml version="1.0" encoding="utf-8"?>
  <soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
    <soap:Body>
      <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
        <ubiNum>500</ubiNum>
      </NumberToWords>
    </soap:Body>
  </soap:Envelope>
XML

# 3. Guardar el XML en un archivo temporal para que Windows lo lea
File.write("temp_soap.xml", cuerpo_xml)

begin
  puts "Conectando al servidor mediante el sistema operativo..."
  
  # 4. Usar curl.exe nativo de Windows para hacer la petición HTTP
  comando = "curl.exe -s -X POST -H \"Content-Type: text/xml; charset=utf-8\" -d @temp_soap.xml #{url}"
  
  respuesta = `#{comando}`

  # 5. Extraer el resultado (¡Ajustado para leer la etiqueta <m:...>!)
  if respuesta =~ /<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/
    puts "Resultado en inglés: #{$1.strip}"
  else
    puts "No se encontró el resultado:"
    puts respuesta
  end
ensure
  # 6. Borrar el archivo temporal sin importar qué pase
  File.delete("temp_soap.xml") if File.exist?("temp_soap.xml")
end