# Compila com UTF-8, basta apenas rodar ./compile-and-run.sh dentro do diretório do projeto
g++ -finput-charset=UTF-8 -fexec-charset=UTF-8 *.cpp -o Client.exe

./Client.exe
