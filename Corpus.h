#ifndef CORPUS_H
#define CORPUS_H

#include "Document.h"
#include <vector>
#include <string>
#include <map>
#include <set>

class Corpus {
private:
    std::vector<Document> documents;
    std::set<std::string> stopWords;
    std::map<std::string, std::string> lemmatization;
    std::map<std::string, int> termIndex;
    std::map<std::string, double> idfValues;
    std::map<std::string, int> documentFrequency;
    
    void buildTermIndex();
    void calculateIdf();
    double calculateCosineSimilarity(int doc1, int doc2) const;
    
public:
    bool loadStopWords(const std::string& filename);
    bool loadLemmatization(const std::string& filename);
    bool loadDocuments(const std::vector<std::string>& filenames);
    
    void processDocuments();
    void printAllTables(std::ostream& out) const;
    void printSimilarityMatrix(std::ostream& out) const;
    
    int getNumDocuments() const { return documents.size(); }
};

#endif
