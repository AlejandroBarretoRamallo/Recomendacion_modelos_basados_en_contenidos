#include "Document.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

Document::Document(const string& filename) : filename(filename) {}

bool Document::load() {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: No se pudo abrir el archivo " << filename << endl;
        return false;
    }
    
    stringstream buffer;
    buffer << file.rdbuf();
    content = buffer.str();
    file.close();
    return true;
}

void Document::processTerms(const set<string>& stopWords, 
                            const map<string, string>& lemmatization) {
    termFrequency.clear();
    terms.clear();
    
    string word;
    stringstream ss(content);
    
    while (ss >> word) {
        // Convertir a minúsculas y limpiar puntuación
        transform(word.begin(), word.end(), word.begin(), ::tolower);
        word.erase(remove_if(word.begin(), word.end(), 
                   [](char c) { return !isalnum(c); }), word.end());
        
        if (word.empty()) continue;
        
        // Aplicar stop words
        if (stopWords.find(word) != stopWords.end()) continue;
        
        // Aplicar lematización
        auto it = lemmatization.find(word);
        if (it != lemmatization.end()) {
            word = it->second;
        }
        
        termFrequency[word]++;
    }
    
    // Crear lista ordenada de términos
    for (const auto& pair : termFrequency) {
        terms.push_back(pair.first);
    }
    sort(terms.begin(), terms.end());
}

void Document::calculateTfIdf(const map<string, double>& idfValues) {
    tfIdf.clear();
    
    // Calcular TF normalizado
    int maxFreq = 0;
    for (const auto& pair : termFrequency) {
        maxFreq = max(maxFreq, pair.second);
    }
    
    for (const auto& pair : termFrequency) {
        double tf = static_cast<double>(pair.second) / maxFreq;
        auto idfIt = idfValues.find(pair.first);
        if (idfIt != idfValues.end()) {
            tfIdf[pair.first] = tf * idfIt->second;
        }
    }
}

void Document::printTable(ostream& out, const map<string, int>& termIndex,
                         const map<string, double>& idfValues) const {
    out << "\n=== Documento: " << filename << " ===" << endl;
    out << setw(8) << "Índice" << setw(20) << "Término" 
        << setw(10) << "TF" << setw(12) << "IDF" 
        << setw(12) << "TF-IDF" << endl;
    out << string(62, '-') << endl;
    
    for (const auto& term : terms) {
        auto indexIt = termIndex.find(term);
        auto tfIt = termFrequency.find(term);
        auto idfIt = idfValues.find(term);
        auto tfidfIt = tfIdf.find(term);
        
        if (indexIt != termIndex.end() && tfIt != termFrequency.end() && 
            idfIt != idfValues.end() && tfidfIt != tfIdf.end()) {
            out << setw(8) << indexIt->second
                << setw(20) << term
                << setw(10) << tfIt->second
                << setw(12) << fixed << setprecision(4) << idfIt->second
                << setw(12) << fixed << setprecision(4) << tfidfIt->second << endl;
        }
    }
}
