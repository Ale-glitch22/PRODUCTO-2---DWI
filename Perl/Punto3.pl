use strict;
use warnings;
use HTTP::Server::Simple::CGI;
use CGI;

# --- CONFIGURACIÓN ---
# Aquí cambias el número que quieres procesar
my $numero_a_leer = 560060; 
# ---------------------

my $server = MyServer->new(8080);
$server->run();

package MyServer;
use base qw(HTTP::Server::Simple::CGI);

sub handle_request {
    my ($self, $cgi) = @_;
    
    # --- 1. Lógica SOAP ---
    my $nombre_temp = "temp.xml";
    my $xml = "<soap:Envelope xmlns:soap='http://schemas.xmlsoap.org/soap/envelope/'><soap:Body><NumberToWords xmlns='http://www.dataaccess.com/webservicesserver/'><ubiNum>$numero_a_leer</ubiNum></NumberToWords></soap:Body></soap:Envelope>";
    open(my $fh, '>', $nombre_temp); print $fh $xml; close $fh;
    
    my $url_soap = 'https://www.dataaccess.com/webservicesserver/NumberConversion.wso';
    my $comando = 'curl.exe -s -X POST -H "Content-Type: text/xml; charset=utf-8" -d @' . $nombre_temp . ' ' . $url_soap;
    my $res_soap = qx($comando);
    unlink($nombre_temp);
    
    my $ingles = ($res_soap =~ /<m:NumberToWordsResult>(.*?)<\/m:NumberToWordsResult>/) ? $1 : "Error";

    # --- 2. Traducción ---
    my $texto_url = $ingles; $texto_url =~ s/ /%20/g;
    my $url_trad = "https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=$texto_url";
    my $res_trad = qx(curl.exe -s "$url_trad");
    my $espanol = ($res_trad =~ /\[\[\["(.*?)"/) ? $1 : "Error";

    # --- 3. Respuesta Personalizada ---
    print "HTTP/1.0 200 OK\r\nContent-Type: text/html; charset=utf-8\r\n\r\n";
    print "<h1>Resultado</h1>";
    print "El número en letras es: <b>$espanol</b>";
}