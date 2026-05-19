#ifndef ML_VARIABLES_H
#define ML_VARIABLES_H

#include "user_base.h"
#include <vector>
#include <map>
#include <string>

class MLVariables : public UserBase {
private:
    std::vector<double> input_features;
    int target_label;
    double prediction_probability;
    double similarity_score;
    std::string user_feedback;
    std::map<std::string, double> feature_importance;
    std::string model_version;
    int training_samples_count;
    double accuracy_score;

protected:
    void validate() const override;

public:
    MLVariables();
    MLVariables(int id, const std::string& n);

    // Getters
    std::vector<double> getInputFeatures() const;
    int getTargetLabel() const;
    double getPredictionProbability() const;
    double getSimilarityScore() const;
    std::string getUserFeedback() const;
    std::map<std::string, double> getFeatureImportance() const;
    std::string getModelVersion() const;
    int getTrainingSamplesCount() const;
    double getAccuracyScore() const;

    // Setters
    void addFeature(double feature);
    void setTargetLabel(int label);
    void setPredictionProbability(double prob);
    void setSimilarityScore(double score);
    void setUserFeedback(const std::string& feedback);
    void setFeatureImportance(const std::string& feature, double importance);
    void setModelVersion(const std::string& version);
    void setTrainingSamplesCount(int count);
    void setAccuracyScore(double score);

    // ML-specific methods
    void normalizeFeatures();
    double calculateEuclideanDistance(const std::vector<double>& other) const;
    double calculateCosineSimilarity(const std::vector<double>& other) const;
    void updateModel(double learning_rate);

    // Overridden virtual functions
    void saveToFile(std::ofstream& file) const override;
    void loadFromFile(std::ifstream& file) override;
    void display() const override;
};

#endif