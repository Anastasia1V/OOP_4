#include "figure.h"
#include "polygon.h"
#include "rhombus.h"
#include <iostream>
#include <string>
#include <memory>

void help()
{
    std::cout << "Команды:\n";
    std::cout << "add 5 - добавить правильный пятиугольник\n";
    std::cout << "add 6 - добавить правильный шестиугольник\n";
    std::cout << "add r - добавить ромб\n";
    std::cout << "list - вся информация\n";
    std::cout << "centers - центр каждой фигуры\n";
    std::cout << "vertices - вершины каждой фигуры\n";
    std::cout << "areas - площадь каждой фигуры\n";
    std::cout << "total - общая площадь\n";
    std::cout << "del N - удалить по индексу\n";
    std::cout << "exit - выход\n";
}

int main()
{
    FiguresList<double> list;
    help();
    while (true)
    {
        std::cout << "Ввод: ";
        std::string str;
        if (!std::getline(std::cin, str))
        {
            break;
        }
        if (str.empty())
        {
            continue;
        }
        if (str == "exit")
        {
            break;
        }
        if (str == "list")
        {
            list.printAll(std::cout);
            continue;
        }
        if (str == "centers")
        {
            list.printCenters(std::cout);
            continue;
        }
        if (str == "vertices")
        {
            list.printVertices(std::cout);
            continue;
        }
        if (str == "areas")
        {
            list.printAreas(std::cout);
            continue;
        }
        if (str == "total")
        {
            std::cout << "Общая площадь = " << list.totalArea() << "\n";
            continue;
        }
        if (str.rfind("del ", 0) == 0)
        {
            try
            {
                std::size_t index = static_cast<std::size_t>(std::stoul(str.substr(4)));
                list.removeAt(index);
                std::cout << "Фигура по индексу " << index << " удалена\n";
            }
            catch (const std::out_of_range &)
            {
                std::cout << "Индекс вне диапазона\n";
            }
            catch (const std::exception &)
            {
                std::cout << "Неверный индекс\n";
            }
            continue;
        }
        if (str.rfind("add ", 0) == 0)
        {
            std::string figure_type = str.substr(4);
            if (figure_type == "5" || figure_type == "6")
            {
                int n = 5;
                if (figure_type == "6")
                {
                    n = 6;
                }
                std::cout << "Ввод (координаты центра): x y r\n";
                double center_x;
                double center_y;
                double r;
                if (!(std::cin >> center_x >> center_y >> r))
                {
                    std::cout << "Неверный ввод\n";
                    std::cin.clear();
                    std::string remain;
                    std::getline(std::cin, remain);
                    continue;
                }
                std::string remain;
                std::getline(std::cin, remain);
                try
                {
                    if (n == 5)
                    {
                        auto p = std::make_shared<Pentagon<double>>((double)center_x, (double)center_y, (double)r);
                        list.pushBack(std::static_pointer_cast<Figure<double>>(p));
                    }
                    else
                    {
                        auto p = std::make_shared<Hexagon<double>>((double)center_x, (double)center_y, (double)r);
                        list.pushBack(std::static_pointer_cast<Figure<double>>(p));
                    }
                    std::cout << "Добавлен многоугольник n = " << n << "\n";
                }
                catch (const std::exception &e)
                {
                    std::cout << "Ошибка создания фигуры: " << e.what() << "\n";
                    continue;
                }
                continue;
            }
            if (figure_type == "r")
            {
                std::cout << "Ввод (координаты центра): d1 d2 x y\n";
                double d1;
                double d2;
                double center_x;
                double center_y;
                if (!(std::cin >> d1 >> d2 >> center_x >> center_y))
                {
                    std::cout << "Неверный ввод\n";
                    std::cin.clear();
                    std::string remain;
                    std::getline(std::cin, remain);
                    continue;
                }
                std::string remain;
                std::getline(std::cin, remain);
                try
                {
                    auto r = std::make_shared<Rhombus<double>>((double)d1, (double)d2, Point<double>((double)center_x, (double)center_y));
                    list.pushBack(std::static_pointer_cast<Figure<double>>(r));
                    std::cout << "Добавлен ромб\n";
                }
                catch (const std::invalid_argument &e)
                {
                    std::cout << "Ошибка создания ромба: " << e.what() << "\n";
                    continue;
                }
                continue;
            }
            std::cout << "Неизвестные аргументы команды add\n";
            continue;
        }
        std::cout << "Неизвестная команда\n";
    }
    std::cout << "Выход\n";
    return 0;
}
