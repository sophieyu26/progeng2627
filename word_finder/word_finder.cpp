#include <iostream>
#include <string>
#include <vector>

int search_word(const std::string& line, const std::string& word){
    for(int i = 0; i + word.size() <= line.size(); i++){
        bool match = true;
        for(int j = 0; match && j < word.size(); j++){
            if(line[i + j] != word[j]){
                match = false;
            }
        }
        if(match){
            return i;
        }
    }
    return -1;
}

bool search_in_rows(const std::vector<std::string>& grid, const std::string& word, std::vector<std::string>& solution){
    for(int i = 0; i < grid.size(); i++){
        int j = search_word(grid[i], word);
        if(j != -1){
            for(int k = 0; k < word.size(); k++){
                solution[i][j + k] = word[k];
            }
            return true;
        }
    }
    return false;
}

std::string get_col(int c, const std::vector<std::string>& grid){
    std::string column;
    for(int i = 0; i < grid.size(); i++){
        column.push_back(grid[i][c]);
    }
    return column;
}

bool search_in_columns(const std::vector<std::string>& grid, const std::string& word, std::vector<std::string>& solution){
    for(int i = 0; i < grid[0].size(); i++){
        int j = search_word(get_col(i, grid), word);
        if(j != -1){
            for(int k = 0; k < word.size(); k++){
                solution[j + k][i] = word[k];
            }
            return true;
        }
    }
    return false;
}

void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
){
    solution.clear();
    not_found.clear();
    for(int i = 0; i < grid.size(); i++){
        solution.push_back(std::string(grid[0].size(), '#'));
    }
    for(int i = 0; i < words.size(); i++){
        if(!search_in_rows(grid, words[i], solution)){
            if(!search_in_columns(grid, words[i], solution)){
                not_found.push_back(words[i]);
            }
        }
    }
}

int main(){
    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };
    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;
    find_words(grid, words, solution, not_found);
    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };
    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};
    if((solution == expected_solution) && (not_found == expected_not_found)){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }
    std::cout << "solution" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }
    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }

    grid = {"zapplexyzwxbotyz"};
    words = {"bot", "apple"};
    find_words(grid, words, solution, not_found); 
    expected_solution = {"#apple#####bot##"};
    expected_not_found = {};
    if((solution == expected_solution) && (not_found == expected_not_found)){
        std::cout << "test passed" << std::endl;
    }
    else{
        std::cout << "test failed" << std::endl;
    }
    std::cout << "solution" << std::endl;
    for(int i = 0; i < solution.size(); i++){
        std::cout << solution[i] << std::endl;
    }
    std::cout << "not found:" << std::endl;
    for(int i = 0; i < not_found.size(); i++){
        std::cout << not_found[i] << std::endl;
    }
}