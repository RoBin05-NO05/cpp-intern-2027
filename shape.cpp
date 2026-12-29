#include <iostream> 
#include <vector>
#include <string> 

class Shape
{
public:
    Shape(){
        std::cout << "construct Shape\n";
    }
    virtual ~Shape(){
        std::cout << "destruct Shape\n";
    }
    // 对照组 去掉virtual关键字
    // ~Shape(){
    //     std::cout << "destruct Shape\n";
    // }
    virtual double area() const = 0;
};

class Circle : public Shape 
{
private:
    double radius;
    static constexpr double PI = 3.14159265358979323846;
    std::string str = std::string(100,'x');
public:
    Circle(double r):radius(r){
        std::cout << "construct Circle\n";
    }
    ~Circle(){
        std::cout << "destruct Circle\n";
    }
    double area() const override {
        return radius * radius * PI;
    }
};

class Rectangle : public Shape
{
private:
    double height;
    double width;
    std::string str = std::string(100,'y');
public:
    Rectangle(double h,double w):height(h), width(w){
        std::cout << "construct Rectangle\n";
    }
    ~Rectangle(){
        std::cout << "destruct Rectangle\n";
    }
    double area() const override {
        return height * width;
    }
};

int main(){
    std::vector<Shape*> shapes;
    shapes.push_back(new Circle(5.0));
    shapes.push_back(new Rectangle(5.0,5.0));

    for(Shape* shape : shapes){
        std::cout << shape->area() << "\n";
    }

    for(Shape* shape : shapes){
        delete shape;
    }

    return 0;
}