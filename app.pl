#!/usr/bin/perl
# Versión 2 — Cliente SOAP + traducción inglés→español vía Google Translate API.
#
# Dependencias:  cpanm --notest SOAP::Lite HTTP::Daemon LWP::UserAgent JSON URI
# Ejecución:     perl app.pl
# Prueba:        http://localhost:8000/?n=10  =>  "diez"

use strict;
use warnings;
use utf8;
binmode(STDOUT, ':utf8');
use SOAP::Lite;
use HTTP::Daemon;
use HTTP::Response;
use LWP::UserAgent;
use URI;
use URI::Escape;
use JSON;

my $wsdl   = 'https://www.dataaccess.com/webservicesserver/NumberConversion.wso?WSDL';

sub traducir_a_espanol {
    my ($texto) = @_;
    my $ua      = LWP::UserAgent->new(timeout => 10);
    $ua->agent('Mozilla/5.0');
    my $encoded = uri_escape($texto);
    my $url     = "https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=$encoded";
    my $resp    = $ua->get($url);
    return $texto unless $resp->is_success;
    my $data = decode_json($resp->content);
    return $data->[0][0][0];
}

my $daemon = HTTP::Daemon->new(LocalPort => 8000, ReuseAddr => 1)
    or die "No se pudo iniciar el servidor: $!";

print 'Servidor en ' . $daemon->url . "\n";

while (my $conn = $daemon->accept) {
    while (my $req = $conn->get_request) {
        my $uri    = URI->new($req->uri->as_string);
        my %params = $uri->query_form;
        my $n      = $params{n} // 0;

        my $soap   = SOAP::Lite->service($wsdl);
        my $ingles = $soap->NumberToWords($n);
        my $esp    = traducir_a_espanol($ingles);

        my $res = HTTP::Response->new(200, 'OK');
        $res->header('Content-Type' => 'text/plain; charset=utf-8');
        $res->content($esp);
        $conn->send_response($res);
    }
    $conn->close;
    undef $conn;
}
