#include <iostream>
#include <windows.h>
#include <ctime>
#include <cstdlib>
#include <time.h>
#include <unistd.h>
#include <string>


using namespace std;

#include "funciones.h"
#include "rlutil.h"

int main(){

    rlutil::setBackgroundColor(rlutil::MAGENTA);
    rlutil::setColor(rlutil::WHITE);
    setlocale(LC_ALL, "Spanish");
    SetConsoleTitle("GRAN CERDO");
    int opcion;
    int primerJuego = 0;
    int vPuntuacionMaxima[1] = {};
    string vNombreMaxima[1] = {};

    while(true){
        system("cls");
        mostrarTitulo();
        rlutil::locate(51, 8);
        cout << "1 - Jugar " << endl;
        rlutil::locate(51, 9);
        cout << "2 - Estadísticas" << endl;
        rlutil::locate(51, 10);
        cout << "3 - Cerditos" << endl;
        rlutil::locate(51, 11);
        cout << "0 - Salir" << endl;

        rlutil::locate(51, 13);
        cout << "Ingrese una opción: ";
        //rlutil::locate(51, 14);
        cin >> opcion;
        system("cls");


        switch (opcion){
            case 1:
                subMenuJugar(vPuntuacionMaxima, vNombreMaxima, primerJuego);

            break;

            case 2:
                menuEstadisticas(vPuntuacionMaxima, vNombreMaxima, primerJuego);

            break;

            case 3:
                menuCerditos();

            break;

            case 0:
                mostrarTitulo();
                rlutil::locate(21, 8);
                cout << "Saliendo del programa. ¡Gracias por jugar!" << endl << endl;
                return 0;
            break;

            default:    system("cls");
                mostrarTitulo();
                //rlutil::setColor(rlutil::RED);
                rlutil::locate(21, 8);
                cout << "La opción ingresada no es válida, intente nuevamente." << endl;
                cout << endl;
                rlutil::locate(21, 10);
                system("pause");
                //rlutil::setColor(rlutil::WHITE);
            break;
        }
    }
}


