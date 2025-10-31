#include "Corpus.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <iomanip>
#include <cmath>
#include <algorithm>
#include <cctype>

using namespace std;

bool Corpus::loadStopWords(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: No se pudo abrir el archivo de stop words " << filename << endl;
        return false;
    }
    
    string word;
    while (file >> word) {
        transform(word.begin(), word.end(), word.begin(),
                  [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
        stopWords.insert(word);
    }
    
    file.close();
    cout << "Stop words cargadas: " << stopWords.size() << endl;
    return true;
}

bool Corpus::loadLemmatization(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: No se pudo abrir el archivo de lematización " << filename << endl;
        return false;
    }
    
    stringstream buffer;
    buffer << file.rdbuf();
    string content = buffer.str();
    file.close();
    
    size_t pos = 0;
    while (pos < content.length()) {
        size_t keyStart = content.find("\"", pos);
        if (keyStart == string::npos) break;
        keyStart++;
        
        size_t keyEnd = content.find("\"", keyStart);
        if (keyEnd == string::npos) break;
        
        string key = content.substr(keyStart, keyEnd - keyStart);
        
        size_t colon = content.find(":", keyEnd + 1);
        if (colon == string::npos) break;
        
        size_t valueStart = content.find("\"", colon + 1);
        if (valueStart == string::npos) break;
        valueStart++;
        
        size_t valueEnd = content.find("\"", valueStart);
        if (valueEnd == string::npos) break;
        
        string value = content.substr(valueStart, valueEnd - valueStart);
        
        transform(key.begin(), key.end(), key.begin(),
                  [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
        transform(value.begin(), value.end(), value.begin(),
                  [](unsigned char c){ return static_cast<char>(std::tolower(c)); });
        lemmatization[key] = value;
        
        pos = valueEnd + 1;
    }
    
    cout << "Reglas de lematización cargadas: " << lemmatization.size() << endl;
    return lemmatization.size() > 0;
}

bool Corpus::loadDocuments(const vector<string>& filenames) {
    for (const auto& filename : filenames) {
        Document doc(filename);
        if (!doc.load()) {
            return false;
        }
        documents.push_back(doc);
    }
    
    cout << "Documentos cargados: " << documents.size() << endl;
    return true;
}

void Corpus::buildTermIndex() {
    set<string> allTerms;
    
    for (const auto& doc : documents) {
        for (const auto& term : doc.getTerms()) {
            allTerms.insert(term);
        }
    }
    
    int index = 0;
    for (const auto& term : allTerms) {
        termIndex[term] = index++;
    }
}

void Corpus::calculateIdf() {
    documentFrequency.clear();
    
    for (const auto& doc : documents) {
        set<string> uniqueTerms(doc.getTerms().begin(), doc.getTerms().end());
        for (const auto& term : uniqueTerms) {
            documentFrequency[term]++;
        }
    }
    
    // IDF suavizado: log(1 + N/df)
    int numDocs = documents.size();
    for (const auto& pair : documentFrequency) {
        idfValues[pair.first] = log(1.0 + static_cast<double>(numDocs) / pair.second);
    }
}

void Corpus::processDocuments() {
    cout << "\n=== Procesando documentos ===" << endl;
    
    for (auto& doc : documents) {
        doc.processTerms(stopWords, lemmatization);
    }
    
    buildTermIndex();
    calculateIdf();
    
    for (auto& doc : documents) {
        doc.calculateTfIdf(idfValues);
    }
    
    cout << "Procesamiento completado." << endl;
}

void Corpus::printAllTables(ostream& out) const {
    out << "\n========================================" << endl;
    out << "TABLAS TF-IDF POR DOCUMENTO" << endl;
    out << "========================================" << endl;
    
    for (const auto& doc : documents) {
        doc.printTable(out, termIndex, idfValues);
    }
}

double Corpus::calculateCosineSimilarity(int doc1, int doc2) const {
    const auto& tfidf1 = documents[doc1].getTfIdf();
    const auto& tfidf2 = documents[doc2].getTfIdf();
    
    double dotProduct = 0.0;
    double norm1 = 0.0;
    double norm2 = 0.0;
    
    for (const auto& pair : tfidf1) {
        const string& term = pair.first;
        double value1 = pair.second;
        
        auto it = tfidf2.find(term);
        if (it != tfidf2.end()) {
            dotProduct += value1 * it->second;
        }
        norm1 += value1 * value1;
    }
    
    for (const auto& pair : tfidf2) {
        norm2 += pair.second * pair.second;
    }
    
    norm1 = sqrt(norm1);
    norm2 = sqrt(norm2);
    
    return (norm1 > 0 && norm2 > 0) ? dotProduct / (norm1 * norm2) : 0.0;
}

void Corpus::printSimilarityMatrix(ostream& out) const {
    out << "\n========================================" << endl;
    out << "MATRIZ DE SIMILITUD COSENO" << endl;
    out << "========================================" << endl;
    
    int numDocs = documents.size();
    
    out << setw(15) << "Documento";
    for (int j = 0; j < numDocs; j++) {
        out << setw(12) << "Doc " + to_string(j);
    }
    out << endl;
    out << string(15 + 12 * numDocs, '-') << endl;
    
    for (int i = 0; i < numDocs; i++) {
        out << setw(15) << "Doc " + to_string(i);
        for (int j = 0; j < numDocs; j++) {
            if (i == j) {
                out << setw(12) << "1.0000";
            } else {
                double similarity = calculateCosineSimilarity(i, j);
                out << setw(12) << fixed << setprecision(4) << similarity;
            }
        }
        out << endl;
    }
}
