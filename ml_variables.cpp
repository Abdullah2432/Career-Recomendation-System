#include "ml_variables.h"
#include <cmath>
#include <algorithm>
#include <numeric>
#include <sstream>
#include <iomanip>
MLVariables::MLVariables() : UserBase(), target_label(-1), prediction_probability(0),
similarity_score(0), model_version("1.0"), training_samples_count(0), accuracy_score(0) {}

MLVariables::MLVariables(int id, const std::string& n)
    : UserBase(id, n), target_label(-1), prediction_probability(0),
    similarity_score(0), model_version("1.0"), training_samples_count(0), accuracy_score(0) {}

void MLVariables::validate() const {
    if (name.empty()) throw EmptyFieldException("Name");
    if (prediction_probability < 0 || prediction_probability > 1)
        throw InvalidInputException("Prediction probability must be between 0 and 1");
    if (similarity_score < 0 || similarity_score > 1)
        throw InvalidInputException("Similarity score must be between 0 and 1");
    if (accuracy_score < 0 || accuracy_score > 1)
        throw InvalidInputException("Accuracy score must be between 0 and 1");
}

// Getters
std::vector<double> MLVariables::getInputFeatures() const { return input_features; }
int MLVariables::getTargetLabel() const { return target_label; }
double MLVariables::getPredictionProbability() const { return prediction_probability; }
double MLVariables::getSimilarityScore() const { return similarity_score; }
std::string MLVariables::getUserFeedback() const { return user_feedback; }
std::map<std::string, double> MLVariables::getFeatureImportance() const { return feature_importance; }
std::string MLVariables::getModelVersion() const { return model_version; }
int MLVariables::getTrainingSamplesCount() const { return training_samples_count; }
double MLVariables::getAccuracyScore() const { return accuracy_score; }

// Setters
void MLVariables::addFeature(double feature) {
    input_features.push_back(feature);
    updateLastModified();
}

void MLVariables::setTargetLabel(int label) {
    target_label = label;
    updateLastModified();
}

void MLVariables::setPredictionProbability(double prob) {
    if (prob < 0 || prob > 1)
        throw InvalidInputException("Prediction probability must be between 0 and 1");
    prediction_probability = prob;
    updateLastModified();
}

void MLVariables::setSimilarityScore(double score) {
    if (score < 0 || score > 1)
        throw InvalidInputException("Similarity score must be between 0 and 1");
    similarity_score = score;
    updateLastModified();
}

void MLVariables::setUserFeedback(const std::string& feedback) {
    user_feedback = feedback;
    updateLastModified();
}

void MLVariables::setFeatureImportance(const std::string& feature, double importance) {
    if (feature.empty()) throw EmptyFieldException("Feature");
    if (importance < 0 || importance > 1)
        throw InvalidInputException("Feature importance must be between 0 and 1");
    feature_importance[feature] = importance;
    updateLastModified();
}

void MLVariables::setModelVersion(const std::string& version) {
    if (version.empty()) throw EmptyFieldException("Model Version");
    model_version = version;
    updateLastModified();
}

void MLVariables::setTrainingSamplesCount(int count) {
    if (count < 0) throw InvalidInputException("Training samples count cannot be negative");
    training_samples_count = count;
    updateLastModified();
}

void MLVariables::setAccuracyScore(double score) {
    if (score < 0 || score > 1)
        throw InvalidInputException("Accuracy score must be between 0 and 1");
    accuracy_score = score;
    updateLastModified();
}

void MLVariables::normalizeFeatures() {
    try {
        if (input_features.empty()) return;

        double min_val = *std::min_element(input_features.begin(), input_features.end());
        double max_val = *std::max_element(input_features.begin(), input_features.end());

        if (max_val - min_val == 0) return;

        for (auto& feature : input_features) {
            feature = (feature - min_val) / (max_val - min_val);
        }
        updateLastModified();
    }
    catch (const std::exception& e) {
        throw CareerSystemException("Feature normalization failed: " + std::string(e.what()));
    }
}

double MLVariables::calculateEuclideanDistance(const std::vector<double>& other) const {
    if (input_features.size() != other.size()) {
        throw InvalidInputException("Feature vectors must have the same size");
    }

    double distance = 0;
    for (size_t i = 0; i < input_features.size(); i++) {
        double diff = input_features[i] - other[i];
        distance += diff * diff;
    }
    return std::sqrt(distance);
}

double MLVariables::calculateCosineSimilarity(const std::vector<double>& other) const {
    if (input_features.size() != other.size()) {
        throw InvalidInputException("Feature vectors must have the same size");
    }

    double dot_product = 0;
    double norm_a = 0;
    double norm_b = 0;

    for (size_t i = 0; i < input_features.size(); i++) {
        dot_product += input_features[i] * other[i];
        norm_a += input_features[i] * input_features[i];
        norm_b += other[i] * other[i];
    }

    if (norm_a == 0 || norm_b == 0) return 0;

    return dot_product / (std::sqrt(norm_a) * std::sqrt(norm_b));
}

void MLVariables::updateModel(double learning_rate) {
    try {
        if (learning_rate <= 0 || learning_rate > 1) {
            throw InvalidInputException("Learning rate must be between 0 and 1");
        }

        // Simplified model update
        training_samples_count++;

        if (!user_feedback.empty()) {
            // Adjust accuracy based on feedback
            if (user_feedback == "Positive") {
                accuracy_score = std::min(1.0, accuracy_score + learning_rate);
            }
            else if (user_feedback == "Negative") {
                accuracy_score = std::max(0.0, accuracy_score - learning_rate);
            }
        }

        updateLastModified();
    }
    catch (const std::exception& e) {
        throw CareerSystemException("Model update failed: " + std::string(e.what()));
    }
}

void MLVariables::saveToFile(std::ofstream& file) const {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot save - file not open");

        file << "ML_VARIABLES\n";
        file << user_id << "\n" << name << "\n";
        file << target_label << "\n";
        file << prediction_probability << "\n";
        file << similarity_score << "\n";
        file << user_feedback << "\n";
        file << model_version << "\n";
        file << training_samples_count << "\n";
        file << accuracy_score << "\n";

        // Save input features
        file << input_features.size() << "\n";
        for (const auto& feature : input_features) {
            file << feature << "\n";
        }

        // Save feature importance
        file << feature_importance.size() << "\n";
        for (const auto& pair : feature_importance) {
            file << pair.first << "\n" << pair.second << "\n";
        }
    }
    catch (const std::exception& e) {
        throw FileOperationException("Save ML variables failed: " + std::string(e.what()));
    }
}

void MLVariables::loadFromFile(std::ifstream& file) {
    try {
        if (!file.is_open()) throw FileOperationException("Cannot load - file not open");

        file >> user_id;
        file.ignore();
        std::getline(file, name);
        file >> target_label;
        file >> prediction_probability;
        file >> similarity_score;
        file.ignore();
        std::getline(file, user_feedback);
        std::getline(file, model_version);
        file >> training_samples_count;
        file >> accuracy_score;
        file.ignore();

        // Load input features
        int featureCount;
        file >> featureCount;
        file.ignore();
        input_features.clear();
        for (int i = 0; i < featureCount; i++) {
            double feature;
            file >> feature;
            file.ignore();
            input_features.push_back(feature);
        }

        // Load feature importance
        int importanceCount;
        file >> importanceCount;
        file.ignore();
        feature_importance.clear();
        for (int i = 0; i < importanceCount; i++) {
            std::string feature;
            double importance;
            std::getline(file, feature);
            file >> importance;
            file.ignore();
            feature_importance[feature] = importance;
        }

        if (file.fail()) {
            throw DataCorruptedException("Failed to read ML variables data");
        }

        validate();
    }
    catch (const CareerSystemException& e) {
        throw;
    }
    catch (const std::exception& e) {
        throw FileOperationException("Load ML variables failed: " + std::string(e.what()));
    }
}

void MLVariables::display() const {
    std::cout << "===== ML Variables =====" << std::endl;
    std::cout << static_cast<const UserBase&>(*this) << std::endl;
    std::cout << "Model Version: " << model_version << std::endl;
    std::cout << "Training Samples: " << training_samples_count << std::endl;
    std::cout << "Accuracy Score: " << (accuracy_score * 100) << "%" << std::endl;
    std::cout << "Target Label: " << target_label << std::endl;
    std::cout << "Prediction Probability: " << (prediction_probability * 100) << "%" << std::endl;
    std::cout << "Similarity Score: " << similarity_score << std::endl;
    std::cout << "User Feedback: " << user_feedback << std::endl;

    std::cout << "Input Features (" << input_features.size() << "): ";
    for (const auto& feature : input_features) {
        std::cout << feature << " ";
    }
    std::cout << std::endl;

    if (!feature_importance.empty()) {
        std::cout << "Feature Importance:" << std::endl;
        for (const auto& pair : feature_importance) {
            std::cout << "  " << pair.first << ": " << (pair.second * 100) << "%" << std::endl;
        }
    }
    std::cout << "=======================" << std::endl;
}