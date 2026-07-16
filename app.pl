#!/usr/bin/perl
# Versión 3 — Conversión nativa de número a letras en español con Lingua::ES::Numeros.
# Equivalente a PHP's NumberFormatter("es", NumberFormatter::SPELLOUT).
#
# Dependencias:  cpanm --notest Lingua::ES::Numeros HTTP::Daemon
# Ejecución:     perl app.pl
# Prueba:        http://localhost:8000/?n=10  =>  "diez"

use strict;
use warnings;
use utf8;
binmode(STDOUT, ':utf8');
use Lingua::ES::Numeros;
use HTTP::Daemon;
use HTTP::Response;
use URI;

my $daemon = HTTP::Daemon->new(LocalPort => 8000, ReuseAddr => 1)
    or die "No se pudo iniciar el servidor: $!";

print 'Servidor en ' . $daemon->url . "\n";

while (my $conn = $daemon->accept) {
    while (my $req = $conn->get_request) {
        my $uri      = URI->new($req->uri->as_string);
        my %params   = $uri->query_form;
        my $n        = $params{n} // 0;

        my $conv      = Lingua::ES::Numeros->new();
        my $resultado = $conv->cardinal($n);

        my $res = HTTP::Response->new(200, 'OK');
        $res->header('Content-Type' => 'text/plain; charset=utf-8');
        $res->content($resultado);
        $conn->send_response($res);
    }
    $conn->close;
    undef $conn;
}
