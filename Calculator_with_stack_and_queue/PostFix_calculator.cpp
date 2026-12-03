#include <bits/stdc++.h>
#include <cstdlib>

bool size_check(std::stack<float> &sk){
  return sk.size() >= 2;
}

float el_calculator(std::string const &exp){

  float value1, value2;
  std::stack<float> values;
  for(int i = 0; i < exp.size(); i++){
    if(exp[i] == ' '){
      continue;
    }

    if(exp[i] >= '0' && exp[i] <= '9'){
      std::string number;
      bool decimal_number = false;

      for(; i < exp.size(); i++){
        if(exp[i] >= '0' && exp[i] <= '9'){
          number += exp[i];
        }

        else if(exp[i] == '.'){
          if(decimal_number){
            std::cout << "INVALID";
            return 0;
          }
          else{
            decimal_number = true;
            number += exp[i];
          }
        }

        else{
          i--;
          break;
        }
      }
      values.push(stof(number));
    }

    else{
      if(size_check(values)){
        value2 = values.top();
        values.pop();
        value1 = values.top();
        values.pop();
        switch (exp[i]) {
          case '+':
            value1 += value2;
            break;
          case '-':
            value1 -= value2;
            break;
          case '*':
            value1 *= value2;
            break;
          case '/':
            if(value2 == 0){
              std::cout << "INVALID";
              exit(0);
            }
            value1 /= value2;
            break;
          default:
            std::cout << "INVALID";
            exit(0);
        }
        values.push(value1);
      }
      else{
        std::cout << "INVALID";
        exit(0);
      }
    }
  }
  
  return values.top();
}

int main (int argc, char *argv[]) {
  std::cout << "calculator: " << el_calculator("6 5 + 4 2 - * 2 / 18 + 6 2 / - 30 * 9 +") << "\n";
  std::cout << "calculator: " << el_calculator("1000 10 / 5 2 * - 3 3 * + 4 / 7 * 12 - 5 / 20 +") << "\n";
  std::cout << "calculator: " << el_calculator("1 2 + 3 8 + * 5 3 + 7 5 + * + 5 - 3 / 10 31 + *") << "\n";
  return 0;
}
