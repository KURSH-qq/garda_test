# Создать директорию сборки
mkdir -p build && cd build

# Сгенерировать Makefile
cmake ..

# Собрать проект
make

# Запустить программу
./http_server
