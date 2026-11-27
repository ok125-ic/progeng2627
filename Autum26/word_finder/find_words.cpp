#include <iostream>
#include <vector>
#include <string>

// finds if word is in string returns index of first letter
int check_sequence(std::string word, std::string str)
{
    if (word.size() > str.size()){
        return -1;
    }

    for (int i = 0; i <= str.size() - word.size(); i++) {
        bool match = true;
        for (int j = 0; j < word.size() && match; j++){
            if (str[i + j] != word[j]){
                match = false;
            }
        }
        if(match){
            return i;
        }
    }
    return -1;
}

void check_rows(std::string word, const std::vector<std::string> &vin, int &row_index, int &col_index){
    for (int i = 0; i<vin.size(); i++){
        if (check_sequence(word, vin[i]) != -1)
        {
            row_index = i;
            col_index = check_sequence(word, vin[i]);
        }
    }
}

void check_columns(std::string word, const std::vector<std::string> &vin, int &row_index, int &col_index){
    for (int i = 0; i < vin[0].size(); i++){
        std::string column;
        for (int j = 0; j < vin.size(); j++){
            column.push_back(vin[j][i]);
        }
        if(check_sequence(word, column) !=-1){
            std::cout << word << "Column Index: " << i << "Row Index: " << check_sequence(word, column) << std::endl;
            row_index = check_sequence(word, column);
            col_index = i;
        }
    }
}

void find_words(const std::vector<std::string> &grid, const std::vector<std::string> &words, std::vector<std::string> &solution, std::vector<std::string> &not_found){
    //set output to array of #
    for (int i = 0; i < grid.size();i++){
        std::string row;
        for (int j = 0; j < grid[0].size(); j++)
        {
            row.push_back('#');
        }
        solution.push_back(row);
    }
    
        for (int i = 0; i < words.size(); i++)
        {
            bool word = false;
            int row_index = -1;
            int col_index = -1;

            //check rows
            check_rows(words[i], grid, row_index, col_index);
            if (row_index != -1)
            {
                word = true;
                for (int j = 0; j < words[i].size(); j++)
                {
                    solution[row_index][col_index + j] = words[i][j];
                }
                row_index = -1;
            }

            //check columns
            check_columns(words[i], grid, row_index, col_index);

            if (row_index != -1)
            {
                word = true;
                for (int j = 0; j < words[i].size(); j++)
                {
                    solution[row_index+j][col_index] = words[i][j];
                }
                row_index = -1;
            }

            if (word == false)
            {
                not_found.push_back(words[i]);
            }
        }
}


int main()
{

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythong"};

    std::vector<std::string> words = {"apple", "bot", "mango", "peanut", "cinnamon", "python"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found);

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "python#"};

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if ((solution == expected_solution) && (not_found == expected_not_found))
    {
        std::cout << "test passed" << std::endl;
    }
    else
    {
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for (int i = 0; i < solution.size(); i++)
    {
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for (int i = 0; i < not_found.size(); i++)
    {
        std::cout << not_found[i] << std::endl;
    }
}