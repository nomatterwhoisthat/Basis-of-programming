#include <fstream>
#include <stack>
#include <map>
#include "Matrix.h"
#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>

std::vector<std::string> parse_input(const std::string& in) {
    std::vector<std::string> result;
    std::istringstream in_stream(in);
    std::string cur_el;

    while (in_stream >> cur_el) {
        //Если это скобка,то помещаем в вектор
        if (cur_el == "(" || cur_el== ")") {
           result.push_back(cur_el);
        } else {
            // Если это не собка,то ищем их
            size_t ind;
            while ((ind = cur_el.find_first_of("()")) != std::string::npos) {
                if (ind > 0) {
                    result.push_back(cur_el.substr(0, ind));  
                }
                result.push_back(std::string(1, cur_el[ind]));  
                cur_el.erase(0, ind + 1);  
            }

            if (!cur_el.empty()) {
                result.push_back(cur_el); 
            }
        }
    }

    return result;
}

enum Command {
    CMD_ASSIGN,
    CMD_ADD,
    CMD_SUBTRACT,
    CMD_MULTIPLY_ELEMENTWISE,
    CMD_DIVIDE_ELEMENTWISE,
    CMD_MULTIPLY,
    CMD_DIVIDE,
    CMD_ZEROS,
    CMD_ONES,
    CMD_EYE,
    CMD_LINSPACE,
    CMD_VERTCAT,
    CMD_HORZCAT,
    CMD_TRANSPOSE,
    CMD_DET,
    CMD_INV,
    CMD_SUM,
    CMD_PROD,
    CMD_MIN,
    CMD_MAX,
    CMD_DISP,
    CMD_UNKNOWN,
    CMD_MAIN_DIAG
};

Command getcmdType(const std::string& cmd) {
   if (cmd == "=") {
        return CMD_ASSIGN;
    }
   if (cmd == "+") {
        return CMD_ADD;
    }
   if (cmd == "-") {
        return CMD_SUBTRACT;
    }
   if (cmd == ".*") {
        return CMD_MULTIPLY_ELEMENTWISE;
    } 
    if (cmd == "./") {
        return CMD_DIVIDE_ELEMENTWISE;
    }
    if (cmd == "*") {
        return CMD_MULTIPLY;
    }
    if (cmd == "/") {
        return CMD_DIVIDE;
    }
    if (cmd == "zeros") {
        return CMD_ZEROS;
    }
    if (cmd == "ones") {
        return CMD_ONES;
    }
    if (cmd == "eye") {
        return CMD_EYE;
    }if (cmd == "linspace") {
        return CMD_LINSPACE;
    }
    if (cmd == "vertcat") {
        return CMD_VERTCAT;
    }
    if (cmd == "horzcat") {
        return CMD_HORZCAT;
    }
    if (cmd == "transpose") {
        return CMD_TRANSPOSE;
    }
    if (cmd == "det") {
        return CMD_DET;
    }
    if (cmd == "inv") {
        return CMD_INV;
    }
    if (cmd == "sum") {
        return CMD_SUM;
    }if (cmd == "prod") {
        return CMD_PROD;
    }
    if (cmd == "min") {
        return CMD_MIN;
    }
    if (cmd == "max") {
        return CMD_MAX;
    }
    if (cmd == "disp") {
        return CMD_DISP;
    }
    if (cmd == "diag") {
        return CMD_MAIN_DIAG;
    }
    return CMD_UNKNOWN;
}




std::map<std::string, Matrix> Matrices;

void calc(std::stringstream& out,const std::vector<std::string>& ch) {
    std::stack<std::string> value_stack;
    std::stack<std::string> cmd_stack;
    size_t num_of_tmp_name= 1;

    for (size_t i= 0; i < ch.size();) {
        while (ch[i] != ")") {
           value_stack.push(ch[i++]);
        }
 
         for (; !value_stack.empty() && value_stack.top() != "("; value_stack.pop()) {
                cmd_stack.push(value_stack.top());
            }

    

             if (!value_stack.empty()) {
                value_stack.pop();  
          }

        std::string cmd = cmd_stack.top();
        cmd_stack.pop();
        std::vector<std::string> str_args;
        while (!cmd_stack.empty()) {
           str_args.push_back(cmd_stack.top());
            cmd_stack.pop();
        }

        std::vector<Matrix> args;

        auto it = str_args.begin();
        std::string name; 
        while (it != str_args.end()) {
            const std::string& arg = *it;
//This line checks if all elements in the range [arg.begin(), arg.end()) are digits
//std::all_of() is function that return true or false for all elements in the given range.
            if (std::all_of(arg.begin(), arg.end(), ::isdigit)) {
                args.push_back(Matrix(std::stoi(arg)));
            } else {
                auto read_matrix = Matrices.find(arg);
                if (read_matrix == Matrices.end()) {
                    if (cmd != "=") {
                        std::cerr << "Unknown matrix: " << arg << '\n';
                        exit(1);
                    } else {
                        name = arg;
                    }
                } else {
                    Matrix tmp_=read_matrix->second;
                    args.push_back(tmp_);
                }
            }

            ++it;
        }
       
        Matrix result;
            BigInteger num_rows = 0;
            BigInteger num_cols = 0;
            std::string name_of_first_arg;
            Command cmdType = getcmdType(cmd);
            size_t _not_letter=std::string::npos;
            Matrix first_= args[0];
    switch (cmdType) {
        case CMD_ASSIGN:
            result = args[0];
            break;
        case CMD_ADD:
            result = args[0] + args[1];
            //std::cout << result << '\n';
            break;
        case CMD_SUBTRACT:
            if (args.size() == 1) {
                result = -args[0];
            } else {
                result = args[0] - args[1];
            }
            break;
        case CMD_MULTIPLY_ELEMENTWISE:
            result = operator*(args[0], args[1]);
            break;
        case CMD_DIVIDE_ELEMENTWISE:
            result = Matrix::div(args[0], args[1]);
            std::cout << "result: " << result << '\n';
            break;
       
        case CMD_MULTIPLY:
         result=args[0]*args[1];
         break;
        case CMD_DIVIDE:
        result=args[0]/args[1];
        break;
        case CMD_ZEROS:
        if (args.size() != 2) {
            throw std::runtime_error("Invalid args for zeros cmd.");
        }
         num_rows = args[0][0][0].get_numer();
         num_cols = args[1][0][0].get_numer();
        result = Matrix::zeros(num_rows, num_cols);
        break;
    case CMD_ONES:
        if (args.size() != 2) {
            throw std::runtime_error("Invalid args for ones cmd.");
        }
         num_rows = args[0][0][0].get_numer();
         num_cols = args[1][0][0].get_numer();
        result = Matrix::ones(num_rows, num_cols);
        break;
     case CMD_EYE:
        if (args.size() != 1) {
            throw std::runtime_error("Invalid args for eye cmd.");
        }
        num_rows = args[0][0][0].get_numer();
        result = Matrix::eye(num_rows);
        break;
     case CMD_LINSPACE:
        if(args.size()!=3){
            throw std::runtime_error("Invalid args for linspace cmd.");
        }
        result=Matrix::linspace(args[0][0][0].get_numer(),args[1][0][0].get_numer(),args[2][0][0].get_numer().to_size_t());
        break;
        case CMD_VERTCAT:
         if(args.empty()){
        throw std::runtime_error("No args provided for vertcat cmd.");
        }
        result=Matrix::vertcat(args);
        break;
        

        case CMD_HORZCAT:
        if(args.empty()){
        throw std::runtime_error("No args provided for vertcat cmd.");
     }
        result=Matrix::horzcat(args);
        break;

        case CMD_TRANSPOSE:
        if (args.size() != 1) {
        throw std::runtime_error("Invalid args for transpose cmd.");
    }
        result=args[0].transpose();
        break;
        case CMD_DET:
         if (args.size() != 1) {
        throw std::runtime_error("Invalid args for det cmd.");
         }
        result=Matrix(args[0].determinant());
        break;

        case CMD_INV:
         if (args.size() != 1) {
        throw std::runtime_error("Invalid args for inv cmd.");
         }
         result=args[0].inv();
         break;
        case CMD_SUM:
        if (args.size() != 1) {
            throw std::runtime_error("Invalid args for sum cmd.");
        }
        result = Matrix(args[0].sum());
        std::cout << "result: " << result << '\n';
        break;

       case CMD_PROD:
        if (args.size() != 1) {
            throw std::runtime_error("Invalid args for prod cmd.");
        }
        result = Matrix(args[0].mult());
        break;

       case CMD_MIN:
        if (args.size() != 2) {
            throw std::runtime_error("Invalid args for min cmd.");
        }
        result = Matrix::min_matrix(args[0], args[1]);
        break;

case CMD_MAIN_DIAG:
    if (args.size() != 1) {
        throw std::runtime_error("Invalid args for diag cmd.");
    }
    result = Matrix(args[0].main_diag());
    break;

case CMD_MAX:
    if (args.size() != 2) {
        throw std::runtime_error("Invalid args for max cmd.");
    }
    result = Matrix::max_matrix(args[0], args[1]);
    break;
case CMD_DISP:
    if (args.empty()) {
        throw std::runtime_error("Invalid args for disp cmd.");
    }

   name_of_first_arg = str_args[0];
   
    if (name_of_first_arg.find("tmp") !=_not_letter) {
        out << "ans";
    } else {
        out<<name_of_first_arg;
    }

    out << args[0] << '\n';
    break;   
        case CMD_UNKNOWN:
            std::cerr << "Unknown cmd: " << cmd << '\n';
            exit(1);
    }
      
     std::string new_name;

    if (cmd == "=")
    {
        new_name = name;
    }
    else
    {
        new_name = "tmp" + std::to_string(num_of_tmp_name);
        ++num_of_tmp_name;
    }

    size_t len=new_name.length() ;
    std::string ch="abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int is_dig=::isdigit(new_name[0]);
    size_t is_letter = new_name.find_first_not_of(ch);

    if (len > 31 or is_dig !=0 or is_letter != _not_letter )
    {
        throw std::runtime_error("Wrong name: " + new_name);
    }

        Matrices[new_name] = result;
        value_stack.push(new_name);
        args.clear();
        while (!cmd_stack.empty())
        {
        cmd_stack.pop();
        }

        ++i;

    }
}



int main(int argc, char* argv[])
{
   
     std::ifstream in(argv[1]);
    if (!in.is_open())
    {
        std::cout << "Can not open input file: " << argv[1] << '\n';
        return 1;
    }
    std::ofstream out(argv[2]);
    if (!out.is_open())
    {
        std::cout << "Can not open output file: " << argv[2] << '\n';
        in.close();
        return 2;
    }

    std::string cur;
    while (std::getline(in, cur))
    {
        if (cur.empty())
        {
            continue;
        }
        std::vector<std::string> ch = parse_input(cur);
        std::stringstream out_res;
        calc(out_res,ch);
    
        out << out_res.str();
        
    }
  return 0;
 }
    
  

