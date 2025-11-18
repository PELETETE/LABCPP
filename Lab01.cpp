#include <iostream>
#include <vector>
#include <functional>
#include <string>
#include <cstdint>
#include <limits>
#include <algorithm>
#include <random>
#include <map>
#include <cmath>
#include <iomanip>
#include <thread>
#include <chrono>

// ============================================
// TÂCHE 1 : Filtrage de points dans une région
// ============================================

struct Point {
    double x, y;
    
    Point(double x = 0, double y = 0) : x(x), y(y) {}
    
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }
};

std::pair<std::vector<Point>, std::vector<Point>> filterPoints(
    const std::vector<Point>& points,
    const std::function<bool(const Point&)>& area) {
    
    std::vector<Point> inside, outside;
    
    for (const auto& point : points) {
        if (area(point)) {
            inside.push_back(point);
        } else {
            outside.push_back(point);
        }
    }
    
    return {inside, outside};
}

bool circleRegion(const Point& p) {
    return (p.x * p.x + p.y * p.y) <= 25.0;
}

bool squareRegion(const Point& p) {
    return (p.x >= -3 && p.x <= 3 && p.y >= -3 && p.y <= 3);
}

bool triangleRegion(const Point& p) {
    return (p.x >= 0 && p.y >= 0 && (p.x + p.y) <= 5);
}

void visualizeResults(const std::vector<Point>& inside, 
                     const std::vector<Point>& outside,
                     const std::string& regionName) {
    
    std::cout << "\n=== " << regionName << " ===\n";
    std::cout << "Points inside (" << inside.size() << "): ";
    for (size_t i = 0; i < std::min(inside.size(), size_t(3)); ++i) {
        std::cout << inside[i] << " ";
    }
    if (inside.size() > 3) std::cout << "...";
    
    std::cout << "\nPoints outside (" << outside.size() << "): ";
    for (size_t i = 0; i < std::min(outside.size(), size_t(3)); ++i) {
        std::cout << outside[i] << " ";
    }
    if (outside.size() > 3) std::cout << "...";
    std::cout << "\n";
}

// ============================================
// TÂCHE 2 : Manipulation des types entiers
// ============================================

void demonstrateIntegerTypes(const std::string& inputStr) {
    std::cout << "\n=== INTEGER TYPE ANALYSIS ===\n";
    std::cout << "Input: " << inputStr << "\n";
    
    try {
        uint64_t uint64_val = std::stoull(inputStr);
        uint32_t uint32_val = static_cast<uint32_t>(std::stoul(inputStr));
        int32_t int32_val = static_cast<int32_t>(std::stol(inputStr));
        int64_t int64_val = std::stoll(inputStr);
        
        std::cout << "uint64_t: " << uint64_val << "\n";
        std::cout << "uint32_t: " << uint32_val << "\n";
        std::cout << "int32_t: " << int32_val << "\n";
        std::cout << "int64_t: " << int64_val << "\n";
        
    } catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }
}

void displayTypeLimits() {
    std::cout << "\n=== TYPE LIMITS ===\n";
    
    std::cout << "uint64_t: " << std::numeric_limits<uint64_t>::min() 
              << " to " << std::numeric_limits<uint64_t>::max() << "\n";
    std::cout << "uint32_t: " << std::numeric_limits<uint32_t>::min() 
              << " to " << std::numeric_limits<uint32_t>::max() << "\n";
    std::cout << "int32_t: " << std::numeric_limits<int32_t>::min() 
              << " to " << std::numeric_limits<int32_t>::max() << "\n";
    std::cout << "int64_t: " << std::numeric_limits<int64_t>::min() 
              << " to " << std::numeric_limits<int64_t>::max() << "\n";
}

// ============================================
// TÂCHE 3 : Distribution binomiale et théorème central limite
// ============================================

void binomialDistributionDemo() {
    std::cout << "\n=== BINOMIAL DISTRIBUTION & CENTRAL LIMIT THEOREM ===\n";
    
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Différentes valeurs de n pour montrer la convergence vers la normale
    std::vector<int> n_values = {5, 10, 20, 50, 100};
    const int trials = 10000;
    
    for (int n : n_values) {
        double p = 0.5; // probabilité de succès
        std::binomial_distribution<> binom(n, p);
        
        std::map<int, int> histogram;
        
        // Génération des échantillons
        for (int i = 0; i < trials; ++i) {
            int result = binom(gen);
            histogram[result]++;
        }
        
        // Calcul des statistiques
        double mean = n * p;
        double stddev = std::sqrt(n * p * (1 - p));
        
        std::cout << "\nBinomial(n=" << n << ", p=" << p << ") - ";
        std::cout << "Theoretical: μ=" << mean << ", σ=" << stddev << "\n";
        
        // Affichage de l'histogramme simplifié
        int max_count = 0;
        for (const auto& pair : histogram) {
            if (pair.second > max_count) max_count = pair.second;
        }
        
        std::cout << "Histogram (scaled):\n";
        for (const auto& pair : histogram) {
            int bar_length = (pair.second * 40) / max_count;
            std::cout << std::setw(3) << pair.first << ": " 
                      << std::string(bar_length, '*') << " (" << pair.second << ")\n";
        }
    }
}

// ============================================
// TÂCHE 4 : Histogramme texte pour distribution de Poisson
// ============================================

void poissonHistogram() {
    std::cout << "\n=== POISSON DISTRIBUTION HISTOGRAM ===\n";
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::poisson_distribution<> poisson(4.0); // λ = 4.0
    
    const int samples = 1000;
    std::map<int, int> frequency;
    
    // Génération des données
    for (int i = 0; i < samples; ++i) {
        int value = poisson(gen);
        frequency[value]++;
    }
    
    // Trouver la fréquence maximale pour la mise à l'échelle
    int max_freq = 0;
    for (const auto& pair : frequency) {
        if (pair.second > max_freq) max_freq = pair.second;
    }
    
    // Affichage de l'histogramme
    std::cout << "Poisson(λ=4.0) - " << samples << " samples\n";
    std::cout << "Value | Frequency | Histogram\n";
    std::cout << "------|-----------|----------\n";
    
    for (const auto& pair : frequency) {
        int bar_length = (pair.second * 50) / max_freq;
        std::cout << std::setw(5) << pair.first << " | "
                  << std::setw(9) << pair.second << " | "
                  << std::string(bar_length, '*') << "\n";
    }
    
    // Calcul des statistiques empiriques
    double empirical_mean = 0.0;
    int total = 0;
    for (const auto& pair : frequency) {
        empirical_mean += pair.first * pair.second;
        total += pair.second;
    }
    empirical_mean /= total;
    
    std::cout << "\nTheoretical mean (λ): 4.0\n";
    std::cout << "Empirical mean: " << std::fixed << std::setprecision(2) << empirical_mean << "\n";
}

// ============================================
// TÂCHE 5 : Manipulation de vecteurs avec algorithmes STL
// ============================================

void vectorManipulationDemo() {
    std::cout << "\n=== VECTOR MANIPULATION WITH STL ALGORITHMS ===\n";
    
    // Création du vecteur initial
    std::vector<int> numbers = {0, 1, -2, 3, 0, -4, 5, -6, 7, 0, -8, 9, 10, 0, -12};
    
    std::cout << "Original vector: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << "\n";
    
    // 1. Supprimer tous les zéros
    auto new_end = std::remove(numbers.begin(), numbers.end(), 0);
    numbers.erase(new_end, numbers.end());
    std::cout << "After removing zeros: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << "\n";
    
    // 2. Supprimer les nombres négatifs pairs
    new_end = std::remove_if(numbers.begin(), numbers.end(), 
                            [](int x) { return x < 0 && x % 2 == 0; });
    numbers.erase(new_end, numbers.end());
    std::cout << "After removing negative even: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << "\n";
    
    // 3. Supprimer les nombres positifs impairs
    new_end = std::remove_if(numbers.begin(), numbers.end(), 
                            [](int x) { return x > 0 && x % 2 != 0; });
    numbers.erase(new_end, numbers.end());
    std::cout << "After removing positive odd: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << "\n";
    
    // Application au filtrage de points
    std::cout << "\n--- Applying to point filtering ---\n";
    std::vector<Point> points = {
        Point(0,0), Point(1,1), Point(2,2), Point(-1,-1), Point(3,3),
        Point(4,0), Point(0,4), Point(-2,-2), Point(5,5), Point(-3,-3)
    };
    
    std::cout << "All points: ";
    for (const auto& p : points) std::cout << p << " ";
    std::cout << "\n";
    
    // Filtrer les points dans le cercle de rayon 3
    auto[inside, outside] = filterPoints(points, [](const Point& p) {
        return (p.x*p.x + p.y*p.y) <= 9.0; // cercle radius 3
    });
    
    std::cout << "Points inside circle (r=3): ";
    for (const auto& p : inside) std::cout << p << " ";
    std::cout << "\n";
}

// ============================================
// FONCTION PRINCIPALE
// ============================================

int main(int argc, char* argv[]) {
    std::cout << "COMPREHENSIVE C++ STL LABORATORY\n";
    std::cout << "================================\n";
    
    // Tâche 1: Filtrage de points
    std::cout << "\n*** TASK 1: POINT FILTERING ***";
    std::vector<Point> testPoints = {
        Point(0,0), Point(1,1), Point(2,3), Point(5,5), Point(-2,-2),
        Point(3,4), Point(-1,2), Point(4,0), Point(0,4), Point(10,10)
    };
    
    auto circleResults = filterPoints(testPoints, circleRegion);
    visualizeResults(circleResults.first, circleResults.second, "CIRCLE REGION");
    
    auto squareResults = filterPoints(testPoints, squareRegion);
    visualizeResults(squareResults.first, squareResults.second, "SQUARE REGION");
    
    auto triangleResults = filterPoints(testPoints, triangleRegion);
    visualizeResults(triangleResults.first, triangleResults.second, "TRIANGLE REGION");
    
    // Tâche 2: Types entiers
    std::cout << "\n*** TASK 2: INTEGER TYPES ***";
    std::string inputNumber = (argc > 1) ? argv[1] : "123456789012";
    demonstrateIntegerTypes(inputNumber);
    displayTypeLimits();
    
    // Tâche 3: Distribution binomiale
    std::cout << "\n*** TASK 3: BINOMIAL DISTRIBUTION ***";
    binomialDistributionDemo();
    
    // Tâche 4: Histogramme Poisson
    std::cout << "\n*** TASK 4: POISSON HISTOGRAM ***";
    poissonHistogram();
    
    // Tâche 5: Manipulation de vecteurs
    std::cout << "\n*** TASK 5: VECTOR MANIPULATION ***";
    vectorManipulationDemo();
    
    // Résumé des fonctionnalités C++ utilisées
    std::cout << "\n=== C++ FEATURES DEMONSTRATED ===\n";
    std::cout << "• STL Containers: vector, map, pair\n";
    std::cout << "• STL Algorithms: remove, remove_if, erase\n";
    std::cout << "• Random distributions: binomial, poisson\n";
    std::cout << "• Lambda expressions and std::function\n";
    std::cout << "• Type limits and numeric conversions\n";
    std::cout << "• Structured bindings (C++17)\n";
    std::cout << "• Operator overloading\n";
    
    return 0;
}