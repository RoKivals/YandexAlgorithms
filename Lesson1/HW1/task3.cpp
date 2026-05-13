#include <iostream>
#include <vector>


bool check_cnt(const int& circles, const int& crests) {
    int diff = crests - circles;
    return diff >= 0 && diff <= 1;
}

int IsRowContainsEqualValues(const std::vector<std::vector<int>>& field, const size_t row_idx) { 
    if (field.size() <= row_idx) throw std::out_of_range("row index is greater than rows count in field"); 
    if (field[row_idx].empty()) return 0;
    const auto first = field[row_idx][0];
    for (int i(0); i < field[row_idx].size(); ++i)  {
        if (field[row_idx][i] != first || field[row_idx][i] == 0) return 0;
    }
    return first;
}

int IsColumnContainsEqualValues(const std::vector<std::vector<int>>& field, const size_t col_idx) {
    if (field[0].size() < col_idx) throw std::out_of_range("x is greater than rows count in v");
    if (field[0].empty()) return 0;

    const auto first = field[0][col_idx];
    for (int idx(0); idx < field.size(); ++idx) {
        if (field[idx][col_idx] != first || field[idx][col_idx] == 0) return 0;
    }
    return first;
}

int WinnerOfMainDiagonal(const std::vector<std::vector<int>>& field) {
    bool main_diag = true;
    if (field.empty()) return 0;
    if (field[0].empty()) return 0;

    int field_size = field.size() - 1;

    auto main = field[0][0];
    for (int idx_x(0); idx_x <= field_size; ++idx_x) {
            if (field[idx_x][idx_x] != main || field[idx_x][idx_x] == 0) return 0;
    }
    return main;
}

int WinnerOfSecondDiagonal(const std::vector<std::vector<int>>& field) {
    if (field.empty()) return 0;
    if (field[0].empty()) return 0;

    int field_size = field.size() - 1;
    auto second = field[0][field_size];

    for (int idx_x(0); idx_x <= field_size; ++idx_x) {
            if (field[idx_x][field_size - idx_x] != second || field[idx_x][field_size - idx_x] == 0) return 0;
    }
    return second;
}

void CheckWinPlayer(const std::vector<std::vector<int>>& field, bool& x_winner, bool& o_winner) { 
    int temp_result;
    
    for (int idx_x(0); idx_x < field.size(); ++idx_x) {
        temp_result = IsRowContainsEqualValues(field, idx_x);
        if (temp_result == 1) x_winner = true;
        if (temp_result == 2) o_winner = true;
    }
    
    for(int idx_y(0); idx_y < field[0].size(); ++idx_y) {
        temp_result = IsColumnContainsEqualValues(field, idx_y);
        if (temp_result == 1) x_winner = true;
        if (temp_result == 2) o_winner = true;
    }

    temp_result = WinnerOfMainDiagonal(field);
    if (temp_result == 1) x_winner = true;
    if (temp_result == 2) o_winner = true;

    temp_result = WinnerOfSecondDiagonal(field);
    if (temp_result == 1) x_winner = true;
    if (temp_result == 2) o_winner = true;
}

int main() {
    std::vector<std::vector<int>> field (3, std::vector<int>(3, 0));
    int crest_cnt = 0;
    int circle_cnt = 0;
    bool x_winner = false, o_winner = false;

    for (int idx_x(0); idx_x < 3; ++idx_x) {
        for (int idx_y(0); idx_y < 3; ++idx_y) {
            std::cin >> field[idx_x][idx_y];
            if (field[idx_x][idx_y] == 1) crest_cnt++;
            if (field[idx_x][idx_y] == 2) circle_cnt++;
        }
    }

    CheckWinPlayer(field, x_winner, o_winner);

    if (!check_cnt(circle_cnt,crest_cnt) || (x_winner and o_winner)) {
        std::cout << "NO";
    } else if (x_winner and crest_cnt == circle_cnt) {
        std::cout << "NO";
    } else if (o_winner and crest_cnt != circle_cnt) {
        std::cout << "NO";
    } else {
        std::cout << "YES";
    }
    return 0;
}