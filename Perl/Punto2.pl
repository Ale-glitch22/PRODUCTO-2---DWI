use strict;
use warnings;
use utf8;

# --- CONFIGURACIÓN ---
my $numero = 45;
my $url_soap = 'https://www.dataaccess.com/webservicesserver/NumberConversion.wso';
my $nombre_temp = "temp.xml";

# --- 1. COMUNICACIÓN SOAP ---
my $xml_payload = "<soap:Envelope xmlns:soap='http://schemas.xmlsoap.org/soap/envelope/'><soap:Body><NumberToWords xmlns='http://www.dataaccess.com/webservicesserver/'><ubiNum>$numero</ubiNum></NumberToWords></soap:Body></soap:Envelope>";

open(my $fh, '>', $nombre_temp) or die "No pude crear $nombre_temp: $!";
print $fh $xml_payload;
close $fh;

# Usamos concatenación para evitar conflicto con el símbolo @ de curl
my $comando_soap = 'curl.exe -s -X POST -H "Content-Type: text/xml; charset=utf-8" -d @' . $nombre_temp . ' ' . $url_soap;
my $respuesta_soap = qx($comando_soap);
unlink($nombre_temp);

# --- 2. PROCESAMIENTO Y TRADUCCIÓN ---
if ($respuesta_soap =~ /<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/) {
    my $texto_ingles = $1;
    print "Inglés: $texto_ingles\n";

    # Preparar texto para URL
    my $texto_url = $texto_ingles;
    $texto_url =~ s/ /%20/g;

    # Llamada al traductor de Google (sin librerías externas)
    my $url_trad = "https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=$texto_url";
    my $respuesta_trad = qx(curl.exe -s "$url_trad");

    # Extracción simple del resultado (sin usar módulo JSON para evitar errores)
    if ($respuesta_trad =~ /\[\[\["(.*?)"/) {
        print "Español: $1\n";
    } else {
        print "Error al traducir.\n";
    }
} else {
    print "Error al conectar con SOAP.\n";
}