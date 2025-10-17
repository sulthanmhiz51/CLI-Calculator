
#include "include/ExpressionEvaluator.hpp"
#include "include/App.hpp"
#include <iomanip>

void garis()
{
    std::cout << "-------------------------------------\n";
}

void App::showMenu()
{
    std::cout << "\n\n\n|============== MENU ==============|\n";
    std::cout << " 1. Start new session     \n";
    std::cout << " 2. Browse your sessions   \n";
    std::cout << " 3. Exit                           \n";
    garis();
    std::cout << "Pilihan: ";
}

void App::printSession()
{
    garis();
    if (isParentCursorValid())
    {
        Queue<Step> &q = getHeadChild();
        if (q.isEmpty())
        {
            std::cout << "  (anak kosong)\n";
        }
        else
        {
            Queue<Step> temp = q;
            int index = 1;
            while (!temp.isEmpty())
            {
                Step h = temp.front();
                std::cout << "  " << index << ". " << h.expression << " = " << h.result << "\n";
                temp.dequeue();
                index++;
            }
        }
    }
    else
    {
        std::cout << "Invalid session.\n";
    }
    garis();
}

void App::navigasiRiwayat()
{
    if (isEmpty())
    {
        std::cout << "Belum ada data disimpan.\n";
        return;
    }

    resetParentCursorToHead();
    char input;
    do
    {
        printSession();
        std::cout << "[N] Next | [P] Previous | [Q] Quit\n";
        std::cout << "Pilihan: ";
        std::cin >> input;
        input = toupper(input);
        typename DoublyLinkedList<Queue<Step>>::NodeType *init = currentParentNode;

        switch (input)
        {
        case 'N':
            moveParentCursorToNext();
            std::cout << "\n\n\n";
            if (init == currentParentNode)
            {
                std::cout << "Sudah di parent terakhir, tidak bisa maju lagi.\n";
            }
            break;

        case 'P':
            moveParentCursorToPrev();
            std::cout << "\n\n\n";
            if (init == currentParentNode)
            {
                std::cout << "Sudah di parent pertama, tidak bisa mundur lagi.\n";
            }
            break;

        case 'Q':
            std::cout << "\n\n\n";
            std::cout << "Kembali ke menu.\n";
            break;

        default:
            std::cout << "\n\n\n";
            std::cout << "Pilihan tidak valid!\n";
            break;
        }
    } while (input != 'Q');
}

void App::printCurrentStep()
{
    Queue<Step> curr = getHeadChild();
    std::cout << "\n\n\n";
    if (!curr.isEmpty())
    {
        if (fmod(curr.back().result, 1.0))
        {
            std::cout << curr.back().expression << " = "
                      << std::noshowpoint << curr.back().result;
        }
        else
        {
            std::cout << curr.back().expression << " = "
                      << curr.back().result;
        }
    }
    else
    {
        std::cout << '-';
    }
    std::cout << std::endl;
}

std::string App::inputExpression()
{
    std::string expr;
    std::getline(std::cin, expr);
    return expr;
}

double App::evaluateExpression(std::string expr)
{
    auto tokens = tokenize(expr);
    auto postfix = toPostfix(tokens);
    double result = evaluatePostfix(postfix);
    return result;
}

void App::start()
{
    int pilihan;
    do
    {
        showMenu();
        std::cin >> pilihan;

         if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Input tidak valid! Masukkan angka antara 1 - 3.\n";
            continue;
        }

        std::cin.ignore();

        switch (pilihan)
        {
        case 1:
        {
            addParent();
            resetParentCursorToHead();

            std::string expr;
            double result;

            char lanjut;
            do
            {
                if (getHeadChild().isEmpty())
                {
                    printCurrentStep();

                    std::cout << "\nEnter expression: ";
                    expr = inputExpression();

                    result = evaluateExpression(expr);

                    Step h{expr, result};
                    getHeadChild().enqueue(h);
                }

                else
                {
                    printCurrentStep();

                    expr = inputExpression();

                    if (std::string("+-*/^").find(expr[0]) == std::string::npos)
                    {
                        throw std::runtime_error("Invalid follow up expression");
                    }

                    std::string newExpr = std::to_string(result) + expr;

                    result = evaluateExpression(newExpr);

                    Step h{expr, result};
                    getHeadChild().enqueue(h);
                }
                std::cout << expr << " = " << result << "\n";
                std::cout << "\nContinue session? (y/n): ";
                std::cin >> lanjut;
                std::cin.ignore();

            } while (tolower(lanjut) == 'y');

            break;
        }

        case 2:
            navigasiRiwayat();
            break;

        case 3:
            std::cout << "Keluar dari program.\n";
            break;

        default:
            std::cout << "Pilihan tidak valid!\n";
            break;
        }

    } while (pilihan != 3);
}
