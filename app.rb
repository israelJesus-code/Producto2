# Versión 2 — Cliente SOAP + traducción inglés→español vía Google Translate API.
#
# Instalación:  gem install savon  (Net::HTTP incluido en stdlib)
# Ejecución:    ruby app.rb
# Prueba:       http://localhost:8000/?n=10  =>  "diez"

require 'savon'
require 'webrick'
require 'net/http'
require 'uri'
require 'json'

WSDL = 'https://www.dataaccess.com/webservicesserver/NumberConversion.wso?WSDL'

def traducir_a_espanol(texto)
  encoded = URI.encode_www_form_component(texto.strip)
  url     = URI("https://translate.googleapis.com/translate_a/single?client=gtx&sl=en&tl=es&dt=t&q=#{encoded}")
  req     = Net::HTTP::Get.new(url)
  req['User-Agent'] = 'Mozilla/5.0'
  res = Net::HTTP.start(url.host, url.port, use_ssl: true) { |http| http.request(req) }
  JSON.parse(res.body)[0][0][0]
rescue StandardError
  texto
end

server = WEBrick::HTTPServer.new(
  Port: 8000,
  Logger: WEBrick::Log.new(nil, 0),
  AccessLog: []
)

server.mount_proc '/' do |req, res|
  n       = (req.query['n'] || '0').to_i
  client  = Savon.client(wsdl: WSDL, log: false)
  result  = client.call(:number_to_words, message: { ubi_num: n })
  ingles  = result.body[:number_to_words_response][:number_to_words_result].strip
  espanol = traducir_a_espanol(ingles)

  res.content_type = 'text/plain; charset=utf-8'
  res.body = espanol
end

trap('INT') { server.shutdown }
puts 'Servidor en http://localhost:8000/'
server.start
