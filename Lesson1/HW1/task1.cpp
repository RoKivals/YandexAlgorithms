#include <iostream>
#include <string>

std::string solution(int a, int b, int c, int d) {
  /*
      (a * x + b) / (c * x + d) = 0
  */

  if (a == 0) {
    if (b == 0) {
      return "INF";
    }
    else {
      return "NO";
    }
  } else {
    auto temp_answer = -b / a;
    auto divider = c * temp_answer + d;
  
    if (divider == 0 || (c == 0 && d == 0))
      return "NO";
    else {
      if (b % a) return "NO";
    }
      return std::to_string(temp_answer);
  }
}

int main() {
  int a, b, c, d;
  std::cin >> a >> b >> c >> d;
  std::cout << solution(a, b, c, d);
  return 0;
}