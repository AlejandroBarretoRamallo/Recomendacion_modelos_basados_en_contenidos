#include "Corpus.h"
#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

void printUsage() {
    cout << "\nUso del programa:" << endl;
    cout << "  ./recomendador <archivo_stop_words> <archivo_lemmatizacion> <doc1.txt> [doc2.txt] ...\n" << endl;
    cout << "Parámetros:" << endl;
    cout << "  <archivo_stop_words>      Archivo con palabras de parada (stop words)" << endl;
    cout << "  <archivo_lemmatizacion>   Archivo con reglas de lematización" << endl;
    cout << "  <doc1.txt> [doc2.txt]...  Documentos a procesar (al menos uno)\n" << endl;
    cout << "Ejemplo:" << endl;
    cout << "  ./recomendador stop_words.txt lemmas.txt doc1.txt doc2.txt doc3.txt\n" << endl;
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        cerr << "Error: Número insuficiente de argumentos" << endl;
        printUsage();
        return 1;
    }
    
    string stopWordsFile = argv[1];
    string lemmatizationFile = argv[2];
    
    vector<string> documentFiles;
    for (int i = 3; i < argc; i++) {
        documentFiles.push_back(argv[i]);
    }
    
    cout << "\n========================================" << endl;
    cout << "SISTEMA DE RECOMENDACIÓN BASADO EN CONTENIDO" << endl;
    cout << "========================================" << endl;
    
    cout << "\n=== CONFIGURACIÓN ===" << endl;
    cout << "Archivo stop words: " << stopWordsFile << endl;
    cout << "Archivo lematización: " << lemmatizationFile << endl;
    cout << "Número de documentos: " << documentFiles.size() << endl;
    
    Corpus corpus;
    
    // Cargar archivos de configuración
    cout << "\n=== CARGANDO ARCHIVOS ===" << endl;
    if (!corpus.loadStopWords(stopWordsFile)) {
        return 1;
    }
    
    if (!corpus.loadLemmatization(lemmatizationFile)) {
        return 1;
    }
    
    // Cargar documentos
    if (!corpus.loadDocuments(documentFiles)) {
        return 1;
    }
    
    // Procesar documentos
    corpus.processDocuments();
    
    // Generar archivo de salida
    ofstream outFile("resultados.txt");
    if (!outFile.is_open()) {
        cerr << "Error: No se pudo crear el archivo de resultados" << endl;
        return 1;
    }
    
    // Imprimir tablas TF-IDF
    corpus.printAllTables(outFile);
    corpus.printAllTables(cout);
    
    // Imprimir matriz de similitud
    corpus.printSimilarityMatrix(outFile);
    corpus.printSimilarityMatrix(cout);
    
    outFile.close();
    
    cout << "\n========================================" << endl;
    cout << "Resultados guardados en: resultados.txt" << endl;
    cout << "========================================" << endl;
    
    return 0;
}
