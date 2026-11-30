#include <iostream>
#include <vector>

void next_binary(std::vector<int> &vin){
    for (int i = 0; i < vin.size(); i++){
        if(vin[vin.size()-1-i] == 0){
            vin[vin.size() - 1 - i] = 1;
            return;
        } else if (vin[vin.size() - 1 - i] == 1){
            vin[vin.size() - 1 - i] = 0;
        }
    }
}

bool rows_in_order(const std::vector<std::vector<int>> &vin, int &row_index){
    // check each successive row comes after
    
    int max_row_index = vin.size() -1;
    row_index = -1;

    std::vector<int> first_vector;

    for (int i = 0; i < vin[0].size(); i++){
        first_vector.push_back(0);
    }
    for (int i = 0; i < vin.size() - 1; i++){
        std::vector<int> binary_num = vin[i];
        next_binary(binary_num);
        while(binary_num != vin[i+1] && binary_num != first_vector){
            next_binary(binary_num);
        }
        if(binary_num == first_vector){
            row_index = i;
            return false;
        }
    }
    return true;
}

int largest_gap(const std::vector<std::vector<int>> &vin){
    int largest_gap = 0;

    for (int i = 0; i < vin.size() - 1; i++)
    {
        std::vector<int> binary_num = vin[i];
        next_binary(binary_num);
        int tmp_largest_gap = 0;
        while (binary_num != vin[i + 1])
        {   
            next_binary(binary_num);
            tmp_largest_gap++;
        }
        if(tmp_largest_gap > largest_gap){
            largest_gap = tmp_largest_gap;
        }
    }
    return largest_gap;
}

int main()
{
    std::vector<std::vector<int>> matrix = {
        {0, 0, 0, 1, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 1, 1, 0},
        {0, 0, 1, 1, 1},
        {0, 1, 0, 1, 1},
        {1, 1, 1, 0, 0}};

    int gap = largest_gap(matrix);

    std::cout << "Largest gap: " << gap << std::endl;

    return 0;
}
