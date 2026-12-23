mkdir -p build
g++ -std=c++20 -Wall -Wextra -Iinclude src/residences/Chambre.cpp tests/residences/test_chambre.cpp -o build/test_chambre && ./build/test_chambre
