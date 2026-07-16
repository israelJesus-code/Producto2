# Versión 1 — Cliente SOAP: consume el servicio NumberConversion y devuelve el número en inglés.
#
# Instalación:  gem install savon
# Ejecución:    ruby app.rb
# Prueba:       http://localhost:8000/?n=10  =>  "ten"

require 'savon'
require 'webrick'

WSDL = 'https://www.dataaccess.com/webservicesserver/NumberConversion.wso?WSDL'

server = WEBrick::HTTPServer.new(
  Port: 8000,
  Logger: WEBrick::Log.new(nil, 0),
  AccessLog: []
)

server.mount_proc '/' do |req, res|
  n       = (req.query['n'] || '0').to_i
  client  = Savon.client(wsdl: WSDL, log: false)
  result  = client.call(:number_to_words, message: { ubi_num: n })
  palabra = result.body[:number_to_words_response][:number_to_words_result].strip

  res.content_type = 'text/plain; charset=utf-8'
  res.body = palabra
end

trap('INT') { server.shutdown }
puts 'Servidor en http://localhost:8000/'
server.start
