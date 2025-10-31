#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>
#include <map>
#include <vector>
#include <set>

class Document {
private:
    std::string filename;
    std::string content;
    std::map<std::string, int> termFrequency;  // TF
    std::map<std::string, double> tfIdf;       // TF-IDF
    std::vector<std::string> terms;            // Términos únicos ordenados
    
public:
    Document(const std::string& filename);
    
    bool load();
    void processTerms(const std::set<std::string>& stopWords, 
                     const std::map<std::string, std::string>& lemmatization);
    void calculateTfIdf(const std::map<std::string, double>& idfValues);
    
    const std::map<std::string, int>& getTermFrequency() const { return termFrequency; }
    const std::map<std::string, double>& getTfIdf() const { return tfIdf; }
    const std::vector<std::string>& getTerms() const { return terms; }
    std::string getFilename() const { return filename; }
    
    void printTable(std::ostream& out, const std::map<std::string, int>& termIndex,
                   const std::map<std::string, double>& idfValues) const;
};

#endif
