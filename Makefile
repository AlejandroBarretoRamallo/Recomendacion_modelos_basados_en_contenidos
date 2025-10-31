all:
	g++ -std=c++17 -Wall -o recomendador *.cc

clean:
	rm -f recomendador resultados.txt
