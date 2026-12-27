//
#pragma once

#include <iostream>
#include <string>
#include <stdexcept>
#include <cmath>
#include <cctype>
#include <algorithm>
#include <sstream>

// 1. CLASS VECTOR
template <typename T>
class Vector {
private:
    T* data_;
    size_t size_;
    size_t capacity_;

    void reallocate(size_t new_cap) {
        T* new_data = new T[new_cap];
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_cap;
    }

public:
    Vector() : data_(new T[8]), size_(0), capacity_(8) {}

    explicit Vector(size_t initial_size, const T& value = T())
        : size_(initial_size), capacity_(initial_size > 0 ? initial_size * 2 : 8) {
        data_ = new T[capacity_];
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = value;
        }
    }

    Vector(const Vector& other)
        : size_(other.size_), capacity_(other.capacity_) {
        data_ = new T[capacity_];
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }

    Vector(Vector&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            T* new_data = new T[other.capacity_];
            for (size_t i = 0; i < other.size_; ++i) {
                new_data[i] = other.data_[i];
            }
            delete[] data_;
            data_ = new_data;
            size_ = other.size_;
            capacity_ = other.capacity_;
        }
        return *this;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            size_ = other.size_;
            capacity_ = other.capacity_;
            other.data_ = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        }
        return *this;
    }

    ~Vector() {
        delete[] data_;
    }

    void push_back(const T& value) {
        if (size_ >= capacity_) {
            reallocate(capacity_ == 0 ? 8 : capacity_ * 2);
        }
        data_[size_++] = value;
    }

    void pop_back() {
        if (size_ == 0) {
            throw std::out_of_range("Vector::pop_back(): vector is empty");
        }
        --size_;
    }

    T& operator[](size_t index) {
        return data_[index];
    }

    const T& operator[](size_t index) const {
        return data_[index];
    }

    T& at(size_t index) {
        if (index >= size_) {
            throw std::out_of_range("Vector::at(): index out of range");
        }
        return data_[index];
    }

    const T& at(size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("Vector::at(): index out of range");
        }
        return data_[index];
    }

    T& back() {
        if (size_ == 0) {
            throw std::out_of_range("Vector::back(): vector is empty");
        }
        return data_[size_ - 1];
    }

    const T& back() const {
        if (size_ == 0) {
            throw std::out_of_range("Vector::back(): vector is empty");
        }
        return data_[size_ - 1];
    }

    size_t size() const noexcept { return size_; }
    size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }

    void clear() noexcept {
        size_ = 0;
    }

    void resize(size_t new_size, const T& value = T()) {
        if (new_size > capacity_) {
            reallocate(std::max(new_size, capacity_ * 2));
        }
        for (size_t i = size_; i < new_size; ++i) {
            data_[i] = value;
        }
        size_ = new_size;
    }

    bool operator==(const Vector& other) const {
        if (size_ != other.size_) return false;
        for (size_t i = 0; i < size_; ++i) {
            if (!(data_[i] == other.data_[i])) return false;
        }
        return true;
    }

    bool operator!=(const Vector& other) const {
        return !(*this == other);
    }
};

// 2. CLASS STACK 
template <typename T>
class Stack {
private:
    Vector<T> data_;

public:
    Stack() = default;

    void push(const T& value) {
        data_.push_back(value);
    }

    T pop() {
        if (empty()) {
            throw std::out_of_range("Stack::pop(): stack is empty");
        }
        T val = data_.back();
        data_.pop_back();
        return val;
    }

    T& top() {
        if (empty()) {
            throw std::out_of_range("Stack::top(): stack is empty");
        }
        return data_.back();
    }

    const T& top() const {
        if (empty()) {
            throw std::out_of_range("Stack::top(): stack is empty");
        }
        return data_.back();
    }

    bool empty() const noexcept {
        return data_.empty();
    }

    size_t size() const noexcept {
        return data_.size();
    }

    void clear() noexcept {
        data_.clear();
    }
};

// 3. CLASS QUEUE
template <typename T>
class Queue {
private:
    Vector<T> buffer_;
    size_t head_;
    size_t tail_;
    size_t count_;

    void expand() {
        size_t old_cap = buffer_.size();
        size_t new_cap = (old_cap == 0) ? 8 : old_cap * 2;

        Vector<T> new_buffer(new_cap);
        for (size_t i = 0; i < count_; ++i) {
            new_buffer[i] = buffer_[(head_ + i) % old_cap];
        }

        buffer_ = std::move(new_buffer);
        head_ = 0;
        tail_ = count_;
    }

public:
    explicit Queue(size_t initial_capacity = 8)
        : buffer_(initial_capacity > 0 ? initial_capacity : 8),
        head_(0),
        tail_(0),
        count_(0) {
    }

    void push(const T& value) {
        if (count_ == buffer_.size()) {
            expand();
        }
        buffer_[tail_] = value;
        tail_ = (tail_ + 1) % buffer_.size();
        ++count_;
    }

    T pop() {
        if (empty()) {
            throw std::out_of_range("Queue::pop(): queue is empty");
        }
        T val = buffer_[head_];
        head_ = (head_ + 1) % buffer_.size();
        --count_;
        return val;
    }

    T& front() {
        if (empty()) {
            throw std::out_of_range("Queue::front(): queue is empty");
        }
        return buffer_[head_];
    }

    const T& front() const {
        if (empty()) {
            throw std::out_of_range("Queue::front(): queue is empty");
        }
        return buffer_[head_];
    }

    T& back() {
        if (empty()) {
            throw std::out_of_range("Queue::back(): queue is empty");
        }
        size_t back_idx = (tail_ == 0) ? (buffer_.size() - 1) : (tail_ - 1);
        return buffer_[back_idx];
    }

    const T& back() const {
        if (empty()) {
            throw std::out_of_range("Queue::back(): queue is empty");
        }
        size_t back_idx = (tail_ == 0) ? (buffer_.size() - 1) : (tail_ - 1);
        return buffer_[back_idx];
    }

    bool empty() const noexcept {
        return count_ == 0;
    }

    size_t size() const noexcept {
        return count_;
    }

    size_t capacity() const noexcept {
        return buffer_.size();
    }

    void clear() noexcept {
        head_ = 0;
        tail_ = 0;
        count_ = 0;
    }
};

// 4. CLASS TRANSLATOR
class Translator {
public:
    enum class TokenType {
        NUMBER,
        OPERATOR,
        LPAREN,
        RPAREN
    };

    struct Token {
        TokenType type;
        double value;
        char op;

        Token() : type(TokenType::NUMBER), value(0.0), op(0) {}
        explicit Token(double val) : type(TokenType::NUMBER), value(val), op(0) {}
        Token(TokenType t, char c) : type(t), value(0.0), op(c) {}
    };

private:
    std::string expression_;

    static int getPriority(char op) {
        switch (op) {
        case '+':
        case '-': return 1;
        case '*':
        case '/': return 2;
        case '~': return 3; 
        default:  return 0;
        }
    }

    static bool isRightAssociative(char op) {
        return op == '~' || op == '^';
    }

    static bool isOperatorChar(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
    }

public:
    Translator() = default;
    explicit Translator(const std::string& expr) : expression_(expr) {}

    void setExpression(const std::string& expr) {
        expression_ = expr;
    }

    const std::string& getExpression() const noexcept {
        return expression_;
    }

    // Лексический + синтаксический анализ
    static Queue<Token> tokenize(const std::string& expr) {
        Queue<Token> tokens;
        size_t i = 0;
        const size_t n = expr.length();
        bool expect_operand = true;
        bool after_binary_operator = false;
        int paren_balance = 0;

        while (i < n) {
            if (std::isspace(static_cast<unsigned char>(expr[i]))) {
                ++i;
                continue;
            }

            // Число
            if (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.') {
                if (!expect_operand) {
                    throw std::invalid_argument("Syntax error: unexpected number");
                }

                size_t start = i;
                bool has_dot = false;

                while (i < n && (std::isdigit(static_cast<unsigned char>(expr[i])) || expr[i] == '.')) {
                    if (expr[i] == '.') {
                        if (has_dot) {
                            throw std::invalid_argument("Lexical error: multiple dots");
                        }
                        has_dot = true;
                    }
                    ++i;
                }

                std::string num_str = expr.substr(start, i - start);
                if (num_str == ".") {
                    throw std::invalid_argument("Lexical error: standalone dot");
                }

                double val = std::stod(num_str);
                tokens.push(Token(val));
                expect_operand = false;
                after_binary_operator = false;
            }
            // Открывающая скобка
            else if (expr[i] == '(') {
                if (!expect_operand) {
                    throw std::invalid_argument("Syntax error: missing operator before '('");
                }
                tokens.push(Token(TokenType::LPAREN, '('));
                ++paren_balance;
                expect_operand = true;
                after_binary_operator = false;
                ++i;
            }
            // Закрывающая скобка
            else if (expr[i] == ')') {
                if (expect_operand) {
                    throw std::invalid_argument("Syntax error: missing operand before ')'");
                }
                --paren_balance;
                if (paren_balance < 0) {
                    throw std::invalid_argument("Syntax error: unmatched ')'");
                }
                tokens.push(Token(TokenType::RPAREN, ')'));
                expect_operand = false;
                ++i;
            }
            // Операторы
            else if (isOperatorChar(expr[i])) {
                char op = expr[i];
                if (expect_operand) {
                    if (op == '-') {
                        tokens.push(Token(TokenType::OPERATOR, '~'));
                        after_binary_operator = true;
                    }
                    else if (op == '+') {
                        if (after_binary_operator) {
                            throw std::invalid_argument("Syntax error: unexpected operator '+'");
                        }
                        after_binary_operator = true;
                    }
                    else {
                        throw std::invalid_argument(std::string("Syntax error: unexpected operator '") + op + "'");
                    }
                }
                else {
                    tokens.push(Token(TokenType::OPERATOR, op));
                    expect_operand = true;
                    after_binary_operator = true;
                }
                ++i;
            }
            else {
                throw std::invalid_argument(std::string("Lexical error: invalid character '") + expr[i] + "'");
            }
        }

        if (paren_balance != 0) {
            throw std::invalid_argument("Syntax error: unclosed parentheses");
        }
        if (expect_operand) {
            throw std::invalid_argument("Syntax error: expression ends with operator or empty");
        }

        return tokens;
    }

    // Перевод в обратную польскую запись
    static Queue<Token> toPostfix(Queue<Token> infix_tokens) {
        Queue<Token> output;
        Stack<Token> op_stack;

        while (!infix_tokens.empty()) {
            Token t = infix_tokens.pop();

            if (t.type == TokenType::NUMBER) {
                output.push(t);
            }
            else if (t.type == TokenType::LPAREN) {
                op_stack.push(t);
            }
            else if (t.type == TokenType::RPAREN) {
                bool found = false;
                while (!op_stack.empty()) {
                    if (op_stack.top().type == TokenType::LPAREN) {
                        op_stack.pop();
                        found = true;
                        break;
                    }
                    output.push(op_stack.pop());
                }
                if (!found) {
                    throw std::invalid_argument("Syntax error: mismatched parentheses");
                }
            }
            else if (t.type == TokenType::OPERATOR) {
                while (!op_stack.empty() && op_stack.top().type == TokenType::OPERATOR) {
                    char top_op = op_stack.top().op;
                    int p_top = getPriority(top_op);
                    int p_curr = getPriority(t.op);

                    if (p_top > p_curr || (p_top == p_curr && !isRightAssociative(t.op))) {
                        output.push(op_stack.pop());
                    }
                    else {
                        break;
                    }
                }
                op_stack.push(t);
            }
        }

        while (!op_stack.empty()) {
            Token top = op_stack.pop();
            if (top.type == TokenType::LPAREN || top.type == TokenType::RPAREN) {
                throw std::invalid_argument("Syntax error: mismatched parentheses");
            }
            output.push(top);
        }

        return output;
    }

    // Строковое представление ОПЗ 
    static std::string toPostfixString(const std::string& expr) {
        Queue<Token> rpn = toPostfix(tokenize(expr));
        std::ostringstream oss;
        bool first = true;

        while (!rpn.empty()) {
            if (!first) oss << " ";
            Token t = rpn.pop();
            if (t.type == TokenType::NUMBER) {
                oss << t.value;
            }
            else {
                oss << t.op;
            }
            first = false;
        }
        return oss.str();
    }

    // Вычисление ОПЗ
    static double evaluatePostfix(Queue<Token> postfix) {
        Stack<double> calc;

        while (!postfix.empty()) {
            Token t = postfix.pop();

            if (t.type == TokenType::NUMBER) {
                calc.push(t.value);
            }
            else if (t.type == TokenType::OPERATOR) {
                if (t.op == '~') {
                    if (calc.empty()) {
                        throw std::runtime_error("Evaluation error: missing operand for unary minus");
                    }
                    double val = calc.pop();
                    calc.push(-val);
                }
                else {
                    if (calc.size() < 2) {
                        throw std::runtime_error("Evaluation error: not enough operands");
                    }
                    double right = calc.pop();
                    double left = calc.pop();

                    switch (t.op) {
                    case '+': calc.push(left + right); break;
                    case '-': calc.push(left - right); break;
                    case '*': calc.push(left * right); break;
                    case '/':
                        if (std::abs(right) < 1e-12) {
                            throw std::domain_error("Math error: division by zero");
                        }
                        calc.push(left / right);
                        break;
                    case '^':
                        calc.push(std::pow(left, right));
                        break;
                    default:
                        throw std::runtime_error("Evaluation error: unknown operator");
                    }
                }
            }
        }

        if (calc.size() != 1) {
            throw std::runtime_error("Evaluation error: malformed expression");
        }
        return calc.pop();
    }

    // Главный метод
    static double calculate(const std::string& expr) {
        Queue<Token> tokens = tokenize(expr);
        Queue<Token> postfix = toPostfix(tokens);
        return evaluatePostfix(postfix);
    }

    double evaluate() const {
        return calculate(expression_);
    }
};

using translator = Translator;