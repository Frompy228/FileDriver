#include "FileDriver.h"
#include <iostream>

int main()
{
    FileDriver driver;

    int choice = -1;

    while (choice != 0)
    {
        std::cout << "\n===== FILE DRIVER =====\n";
        std::cout << "1. Otkrit file\n";
        std::cout << "2. Otkluchit tekushiy potok\n";
        std::cout << "3. Zakrit tekushiy potok\n";
        std::cout << "4. Prochitat symbol\n";
        std::cout << "5. Prochitat blok dannih\n";
        std::cout << "6. Prochitat int\n";
        std::cout << "7. Prochitat float\n";
        std::cout << "8. Prochitat double\n";
        std::cout << "9. Vernutsya v nachalo file\n";
        std::cout << "10. Proverit EOF\n";
        std::cout << "0. Vihod\n";
        std::cout << "Viberite deistvie: ";

        std::cin >> choice;

        if (!std::cin)
        {
            break;
        }

        switch (choice)
        {
        case 1:
        {
            char filename[256] = {};
            int type = 0;
            int mode = 0;

            std::cout << "Nazvanie file: ";
            std::cin.width(256);
            std::cin >> filename;

            std::cout << "1. C nebuferizirovanniy\n";
            std::cout << "2. C buferizirovanniy\n";
            std::cout << "3. C++\n";
            std::cout << "Viberite tip: ";
            std::cin >> type;

            std::cout << "1. Text\n";
            std::cout << "2. Binary\n";
            std::cout << "Viberite rezhim: ";
            std::cin >> mode;

            SourceType sourceType;
            FileMode fileMode;

            if (type == 1)
            {
                sourceType = Unbuffered;
            }
            else if (type == 2)
            {
                sourceType = Buffered;
            }
            else if (type == 3)
            {
                sourceType = CppStream;
            }
            else
            {
                std::cout << "Neverniy tip\n";
                break;
            }

            if (mode == 1)
            {
                fileMode = Text;
            }
            else if (mode == 2)
            {
                fileMode = Binary;
            }
            else
            {
                std::cout << "Neverniy rezhim\n";
                break;
            }

            if (driver.open(filename, sourceType, fileMode))
            {
                std::cout << "File otkrit\n";
            }
            else
            {
                std::cout << "Oshibka otkritiya\n";
            }

            break;
        }

        case 2:
        {
            driver.detach();
            break;
        }

        case 3:
        {
            driver.close();
            break;
        }

        case 4:
        {
            char symbol;

            if (driver.readChar(&symbol) == 1)
            {
                std::cout << symbol << std::endl;
            }
            else
            {
                std::cout << "Oshibka chteniya ili EOF\n";
            }

            break;
        }

        case 5:
        {
            char massiv[1024];
            int size = 0;

            std::cout << "Skolko bait prochitat: ";
            std::cin >> size;

            if (size <= 0 || size > 1024)
            {
                std::cout << "Neverniy razmer\n";
                break;
            }

            int count = driver.read(massiv, size);

            if (count > 0)
            {
                std::cout.write(massiv, count);
                std::cout << std::endl;

                std::cout << "Prochitano bait: "
                    << count << std::endl;
            }
            else
            {
                std::cout << "Oshibka chteniya ili EOF\n";
            }

            break;
        }

        case 6:
        {
            int value;

            if (driver.read(value) == 1)
            {
                std::cout << value << std::endl;
            }
            else
            {
                std::cout << "Chislo ne prochitano\n";
            }

            break;
        }

        case 7:
        {
            float value;

            if (driver.read(value) == 1)
            {
                std::cout << value << std::endl;
            }
            else
            {
                std::cout << "Chislo ne prochitano\n";
            }

            break;
        }

        case 8:
        {
            double value;

            if (driver.read(value) == 1)
            {
                std::cout << value << std::endl;
            }
            else
            {
                std::cout << "Chislo ne prochitano\n";
            }

            break;
        }

        case 9:
        {
            driver.reset();
            break;
        }

        case 10:
        {
            if (driver.eof())
            {
                std::cout << "Stek pust\n";
            }
            else
            {
                std::cout << "Est podkluchennie potoki\n";
            }

            break;
        }

        case 0:
        {
            std::cout << "Vihod iz programmi\n";
            return 0;
        }

        default:
        {
            std::cout << "Neverniy punkt menu\n";
            break;
        }
        }
    }

    return 0;
}