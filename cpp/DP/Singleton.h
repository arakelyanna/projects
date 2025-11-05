#pragma once
#include <iostream>
#include <memory>

class ScoreManager_lazy
{
private:
    unsigned int score;
    static std::unique_ptr<ScoreManager_lazy> instance;
    ScoreManager_lazy(): score(0) { std::cout << "lazy constructor\n"; }
public:
    ScoreManager_lazy(const ScoreManager_lazy&) = delete;
    ScoreManager_lazy(ScoreManager_lazy&&) = delete;

    static ScoreManager_lazy* getInstance(){
        if (!instance)
        {
            instance = std::unique_ptr<ScoreManager_lazy>(new ScoreManager_lazy);
        }
        return instance.get();
    }
    size_t get_score(){
        return score;
    }
    void set_score(const unsigned int& new_score){
        score = new_score;
    }
};
std::unique_ptr<ScoreManager_lazy> ScoreManager_lazy::instance = nullptr;

class ScoreManager_eager
{
private:
    unsigned int score;
    static std::unique_ptr<ScoreManager_eager> instance;
    ScoreManager_eager(): score(0) { std::cout << "eager constructor\n"; }
public:
    ScoreManager_eager(const ScoreManager_eager&) = delete;
    ScoreManager_eager(ScoreManager_eager&&) = delete;

    static ScoreManager_eager* getInstance(){
        return instance.get();
    }
};

std::unique_ptr<ScoreManager_eager> instance = std::make_unique<ScoreManager_eager>();
