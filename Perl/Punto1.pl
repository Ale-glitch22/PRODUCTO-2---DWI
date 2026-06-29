use strict;
use warnings;
use utf8;

my $numero = 2;
my $url = 'https://www.dataaccess.com/webservicesserver/NumberConversion.wso';

my $xml_payload = <<"XML";
<?xml version="1.0" encoding="utf-8"?>
<soap:Envelope xmlns:soap="http://schemas.xmlsoap.org/soap/envelope/">
  <soap:Body>
    <NumberToWords xmlns="http://www.dataaccess.com/webservicesserver/">
      <ubiNum>$numero</ubiNum>
    </NumberToWords>
  </soap:Body>
</soap:Envelope>
XML

# 1. Guardamos el XML en un archivo temporal
my $temp_file = "temp_soap.xml";
open(my $fh, '>', $temp_file) or die "No pude crear el archivo: $!";
print $fh $xml_payload;
close $fh;

my $comando = 'curl.exe -s -X POST -H "Content-Type: text/xml; charset=utf-8" -d @temp_soap.xml ' . $url;
my $respuesta = qx($comando);

unlink($temp_file);

if ($respuesta =~ /<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/) {
    print "Resultado recibido: " . $1 . "\n";
} else {
    print "Error o formato inesperado en la respuesta:\n$respuesta\n";
}