#include <cstdlib>
#include <iostream>
#include <stack>
#include <string>

void calculator(std::stack<float> &values, std::stack<char> &operators){
  bool is_end = false;
  if(operators.top() == ')'){
    is_end = true;
    operators.pop();
  }

  char ope = 0;
  float value1, value2;
  while(!operators.empty()){
    if(operators.top() == '('){
      if(is_end){
        operators.pop();
      }
      return;
    }

    else{
      char temp = operators.top();

      if((ope == '*' || ope == '/') && (temp == '+' || temp == '-') && is_end == false){
        return;
      }

      if(values.size() < 2){
        std::cout << "NOT ENOUGH VALUES";
        std::exit(0);
      }

      value2 = values.top();
      values.pop();
      value1 = values.top();
      values.pop();
      operators.pop();
      ope = temp;

      switch (ope) {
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
            std::cout << "CANT DIVIDE WITH 0";
            exit(0);
          }
          value1 /= value2;
          break;
      }

      values.push(value1);
    }
  }
} 

float le_solution(std::string const &exp){
  std::stack<float> values;
  std::stack<char> operators;

  operators.push('(');

  for (int i = 0; i < exp.size(); i++) {
    if(exp[i] >= '0' && exp[i] <= '9'){
      std::string number;
      bool decimal_number = false;

      for (; i < exp.size(); i++){
        if(exp[i] >= '0' && exp[i] <= '9'){
          number += exp[i];
        }
        else if(exp[i] == '.'){
          if(decimal_number){
            std::cout << "INVALID NUMBER";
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
      switch (exp[i]){
        case '+':
          if(operators.top() != ')'){
            operators.push(')');
            calculator(values, operators);
            operators.push('(');
          }
          operators.push('+');
          break;
        case '-':
          if(operators.top() != ')'){
            operators.push(')');
            calculator(values, operators);
            operators.push('(');
          }
          operators.push('-');
          break;
        case '*':
          if(operators.top() == '*' || operators.top() == '/'){
            calculator(values, operators);
          }
          operators.push('*');
          break;
        case '/':
          if(operators.top() == '*' || operators.top() == '/'){
            calculator(values, operators);
          }
          operators.push('/');
          break;
        case '(':
          operators.push('(');
          break;
        case ')':
          operators.push(')');
          calculator(values, operators);
          break;
        default:
          std::cout << "INVALID";
          exit(0);
      }
    }
  }

  while(!operators.empty()){
    operators.push(')');
    calculator(values, operators);
  }

  return values.top();
}

int main (int argc, char *argv[]) {
  std::cout << "calculator: " << le_solution("((35+5)/4)*(19-3)+2.8") << "\n";
  std::cout << "calculator: " << le_solution("100/(6.5*(4+6))-15/3+8") << "\n";
  std::cout << "calculator: " << le_solution("(((3+7)*2-5)/3)*(4+1.5)") << "\n";
  return 0;
}
