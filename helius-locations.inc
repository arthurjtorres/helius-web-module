# Conteúdo comum dos server da 80 e da 443 (incluído em nginx.conf)
root /usr/share/nginx/html;

# No nível server, para valer em todas as respostas: um add_header dentro de um location anularia estes
add_header X-Frame-Options "DENY" always;
add_header X-Content-Type-Options "nosniff" always;
add_header Referrer-Policy "strict-origin-when-cross-origin" always;

location = /health {
  access_log off;
  default_type text/plain;
  return 200 'ok';
}

# Proxy das APIs (T24). Destino em variável + resolver: o nginx sobe com uma API fora
# e reresolve o IP quando o deploy recria o container
resolver 127.0.0.11 valid=10s ipv6=off;
proxy_set_header Host $http_host;
proxy_set_header X-Forwarded-For $remote_addr;
proxy_set_header X-Forwarded-Proto $scheme;
client_max_body_size 1m;
# As APIs usam helmet: sem isto os cabeçalhos de segurança de cima saem duplicados e conflitantes
proxy_hide_header X-Frame-Options;
proxy_hide_header X-Content-Type-Options;
proxy_hide_header Referrer-Policy;

location /api/control/ {
  set $up http://modulo-controle:1010;
  rewrite ^/api/control/(.*)$ /$1 break;
  proxy_pass $up;
}

location /api/registry/ {
  set $up http://modulo-cadastro:1000;
  rewrite ^/api/registry/(.*)$ /$1 break;
  proxy_pass $up;
}

# Importação em lote de funcionários: único corpo de até 5 MB
location = /api/registry/employee/bulk {
  client_max_body_size 5m;
  proxy_read_timeout 120s;
  set $up http://modulo-cadastro:1000;
  rewrite ^/api/registry/(.*)$ /$1 break;
  proxy_pass $up;
}

location /api/operations/ {
  set $up http://modulo-operacional:1020;
  rewrite ^/api/operations/(.*)$ /$1 break;
  proxy_pass $up;
}

location /api/juristic/ {
  set $up http://modulo-juridico:1030;
  rewrite ^/api/juristic/(.*)$ /$1 break;
  proxy_pass $up;
}

# SPA com rotas por caminho: qualquer rota sem arquivo devolve o index.html (F5 em /home/...)
location / {
  try_files $uri $uri/ /index.html;
}
