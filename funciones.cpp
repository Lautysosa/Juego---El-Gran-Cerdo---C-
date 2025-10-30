#include <iostream>
#include <windows.h>
#include <ctime>
#include <cstdlib>
#include <time.h>
#include <unistd.h>
#include <string>
#include <limits>



using namespace std;

#include "funciones.h"
#include "rlutil.h"

void subMenuJugar(int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego){
    int opcion;
    int menu;
    while(menu){
        system("cls");
        mostrarTitulo();
        rlutil::locate(51, 8);
        cout << "1 - Jugar " << endl;
        rlutil::locate(51, 9);
        cout << "2 - Modo Prueba" << endl;
        rlutil::locate(51, 10);
        cout << "0 - Volver" << endl << endl;
        rlutil::locate(51, 12);
        cout << "Ingrese una opción: ";
        cin >> opcion;
        system("cls");
        switch (opcion){
            case 1: menuJugar(vPuntuacionMaxima, vNombreMaxima, primerJuego);

            break;

            case 2: menuPrueba(vPuntuacionMaxima, vNombreMaxima, primerJuego);

            break;

            case 0: menu = false;

            break;

            default:    system("cls");
                mostrarTitulo();
                rlutil::locate(51, 8);
                cout << "La opción ingresada no es válida, intente nuevamente." << endl;
                rlutil::locate(51, 10);
                system("pause");
            break;
        }
    }
}

void mostrarTitulo(){
    rlutil::locate(46, 2);
    cout << "                El Gran Cerdo                  " << endl;
    rlutil::locate(20, 4);
    cout<<"---------------------------------------------------------------------------------------------------------";
}

void menuJugar(int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego){
    system("cls");
    srand(time(NULL));                                        //Generamos la semilla en el menu
    int dados = 2;
    int cerdito = 0, cerditoEmpatado = 0;
    int vOinks[2] = {};
    int vTrufasTotales [2] = {};
    char jugador1[30];
    char jugador2[30];
    string jugadores [2];                                        //
    registrarJugador(jugador1, jugador2);
    quienArranca(jugador1, jugador2, jugadores, dados);
    rlutil::locate(21, 24);
    system("pause");
    rondas(jugadores, dados, cerdito, vOinks, vTrufasTotales, cerditoEmpatado);
    calcularResultados (jugadores, cerditoEmpatado, cerdito, vOinks, vTrufasTotales, vPuntuacionMaxima, vNombreMaxima, primerJuego);
    rlutil::locate(21, 24);
    system("pause");
}

void menuEstadisticas(int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego){
    if (primerJuego == 0){
        mostrarTitulo();
        rlutil::locate(21, 8);
        cout << "Aun no hay estadísticas disponibles." << endl;
        rlutil::locate(21, 10);
        system ("pause");
    }
    else {
        mostrarTitulo();
        rlutil::locate(21, 8);
        cout << "El puntaje máximo es de " << vPuntuacionMaxima[0] << ", hecho por el jugador " <<  vNombreMaxima[0] << "." << endl;
        rlutil::locate(21, 10);
        system ("pause");
    }
}

void menuCerditos(){
	mostrarTitulo();
	rlutil::locate(21, 8);
	cout << "INTEGRANTES: " << endl;
	rlutil::locate(35, 8);
	cout << ". Aguilera, Alejandro" << endl;
	rlutil::locate(35, 9);
	cout << ". Castro, Nicolas" << endl;
	rlutil::locate(35, 10);
	cout << ". Reynoso, Sergio" << endl;
	rlutil::locate(35, 11);
	cout << ". Sosa, Lautaro" << endl;

	rlutil::locate(60, 8);
	cout << "LEGAJOS: " << endl;
	rlutil::locate(70, 8);
	cout << ". 28707" << endl;
	rlutil::locate(70, 9);
	cout << ". 28035" << endl;
	rlutil::locate(70, 10);
	cout << ". 27538" << endl;
	rlutil::locate(70, 11);
	cout << ". 28258" << endl;

    rlutil::locate(21, 13);
	cout << "NOMBRE DEL EQUIPO: BANDA XXI." << endl;

	rlutil::locate(21, 15);
	system("pause");
}

//Para saber quien empieza, necesitamos saber quien suma mas en los dados, o el que tiene el numero maximo
void sumayMaximo (int v[2], int vjm[2]){                  //Pedimos 2 vectores para saber el numero de los dados y otro para que nos devuelva lo que pedimos
    vjm[0] = v[0] + v[1];                                 //Posicion 1 del vector nos da la suma de los dados

	if (v[0]<v[1]){                                         //Posicion 2 del vector nos da el maximo de los dos dados
		vjm[1] = v[1];
		}
		else {
			vjm[1] = v[0];
		}
}

//Ver quien arranca
void quienArranca(char jugador1[], char jugador2[], string jugadores [], int dados){
    int vj1[2], vj2[2], vjm1[2], vjm2[2];
    bool empate = true;
    while (empate){
        system("cls");
        mostrarTitulo();
        rlutil::locate(51, 8);
        cout << "Se tiran los dados para saber quien comienza: ";
        tirar2Dados(vj1, dados);
        rlutil::locate(21, 10);
        cout << "Dados del jugador " << jugador1 << ": " << endl;

        mostrarDado1(vj1, dados);

        sumayMaximo(vj1, vjm1);
        rlutil::locate(21, 20);
        cout << "Suman " << vjm1[0] << " y el máximo es " << vjm1 [1] << endl << endl;

        tirar2Dados(vj2, dados);
        rlutil::locate(106, 10);
        cout << "Dados del jugador " << jugador2 << ": " << endl;
        mostrarDado2(vj2, dados);

        sumayMaximo(vj2, vjm2);
        rlutil::locate(106, 20);
        cout << "Suman " << vjm2[0] << " y el máximo es " << vjm2 [1];

        if (vjm1[0]>vjm2[0]){
            rlutil::locate(57, 22);
            cout << "Empieza el jugador " << jugador1 << "." <<endl;
            empate = false;
            jugadores[0] = jugador1;
            jugadores[1] = jugador2;
        }
        else {
            if (vjm1[0]<vjm2[0]){
                rlutil::locate(57, 22);
                cout << "Empieza el jugador " << jugador2 << "."<<endl;
                empate = false;
                jugadores[0] = jugador2;
                jugadores[1] = jugador1;
            }
            else {
                if(vjm1[1]>vjm2[1]){
                    rlutil::locate(57, 22);
                    cout << "Empieza el jugador " << jugador1 << "."<<endl;
                    empate = false;
                    jugadores[0] = jugador1;
                    jugadores[1] = jugador2;
                }
                else {
                    if (vjm1[1]<vjm2[1]){
                        rlutil::locate(57, 22);
                        cout << "Empieza el jugador " << jugador2 << "."<<endl;
                        empate = false;
                        jugadores[0] = jugador2;
                        jugadores[1] = jugador1;
                    }
                    else {
                        rlutil::locate(57, 22);
                        cout << "Hubo empate, se vuelven a tirar los dados."<<endl;
                        rlutil::locate(57, 24);
                        system("pause");
                    }
                }
            }
        }
    }
}

//Tirar 2 dados
void tirar2Dados(int v[], int dados){
    int i;
    for( i=0; i<dados; i++ ){
        v[i]=(rand()%6)+1;
    }
}

void mostrarDado1 (int v[], int dados){
        rlutil::locate(21, 14);
        cout<<"   1            2";
        rlutil::locate(21, 15);
        cout<<"+-----+      +-----+";
        rlutil::locate(21, 16);
        cout<<"|     |      |     |";
        rlutil::locate(21, 17);
        cout<<"|  "<<v[0]<<"  |      |  "<<v[1]<<"  |";
        rlutil::locate(21, 18);
        cout<<"|     |      |     |";
        rlutil::locate(21, 19);
        cout<<"+-----+      +-----+";
}

void mostrarDado2 (int v[], int dados){
        rlutil::locate(106, 14);
        cout<<"   1            2";
        rlutil::locate(106, 15);
        cout<<"+-----+      +-----+";
        rlutil::locate(106, 16);
        cout<<"|     |      |     |";
        rlutil::locate(106, 17);
        cout<<"|  "<<v[0]<<"  |      |  "<<v[1]<<"  |";
        rlutil::locate(106, 18);
        cout<<"|     |      |     |";
        rlutil::locate(106, 19);
        cout<<"+-----+      +-----+";
}


//Muestra 2 dados.
void mostrar2Dados(int v[], int dados){
    if(dados == 2){
        rlutil::locate(21, 10);
        cout<<"   1            2";
        rlutil::locate(21, 11);
        cout<<"+-----+      +-----+";
        rlutil::locate(21, 12);
        cout<<"|     |      |     |";
        rlutil::locate(21, 13);
        cout<<"|  "<<v[0]<<"  |      |  "<<v[1]<<"  |";
        rlutil::locate(21, 14);
        cout<<"|     |      |     |";
        rlutil::locate(21, 15);
        cout<<"+-----+      +-----+";

    }
    else{
        rlutil::locate(21, 10);
        cout<<"   1            2            3";
        rlutil::locate(21, 11);
        cout<<"+-----+      +-----+      +-----+";
        rlutil::locate(21, 12);
        cout<<"|     |      |     |      |     |";
        rlutil::locate(21, 13);
        cout<<"|  "<<v[0]<<"  |      |  "<<v[1]<<"  |      |  "<<v[2]<<"  |";
        rlutil::locate(21, 14);
        cout<<"|     |      |     |      |     |";
        rlutil::locate(21, 15);
        cout<<"+-----+      +-----+      +-----+";

    }
}


//Ingresar nombres de jugadores
void registrarJugador(char jugador1[], char jugador2[]){
    system("cls");
    mostrarTitulo();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');                   //Buscada en Chat GPT4
    rlutil::locate(21, 10);
    cout << "Nombre del jugador 1: " << endl;
    rlutil::locate(21, 11);
    cin.getline (jugador1, 30);
    rlutil::locate(106, 10);
    cout << "Nombre del jugador 2: " << endl;
    rlutil::locate(106,11);
    cin.getline (jugador2, 30);
    cout << endl;

}


void rondas(string jugadores[], int dados, int &cerdito, int vOinks[],int vTrufasTotales [], int &cerditoEmpatado){
    const int rondas = 5;
    const int j12 = 2;                                         //Cantidad de jugadores
    int vDados[dados];
    char continuarRonda;
    int vTrufasPorRonda[j12] = {};
    int contadorTiradas = 0, mayorTiradas = 0;
    for (int i = 0; i<rondas ; i++){                           //Rondas
        for (int j = 0; j<j12; j++){
            bool seguirTurno = true;
            while (seguirTurno){                               //Turnos
                bool continuar = true;
                system("cls");
                contadorTiradas++;
                interfazRondas (jugadores, j, i, vTrufasTotales, contadorTiradas);
                inicializarVector (vDados, dados);
                tirar2Dados (vDados, dados);
                mostrar2Dados (vDados, dados);

                bool asesNo = buscasAs(vDados, dados);

                bool distintos = dadosDistintos (vDados, dados);

                bool noTresDadosDosAses = tresDadosDosAses (dados, vDados);

                int op = opcion(dados, asesNo, distintos, noTresDadosDosAses);

                switch (op){                                  //Caso 1, dos dados, no as y distintos. Caso 2, dos dados, no as e iguales. Caso 3, dos dados distintos y as. Caso 4, dos dados igual y as

                    case 1:                                   //Caso 1, dos dados, no as y distintos. Agregar contador para saber cuántas rondas hizo.
                        for (int k = 0; k < dados; k++){
                            vTrufasPorRonda[j] += vDados[k];
                        }
                        rlutil::locate(21, 17);
                        cout << "Sumaste " << vTrufasPorRonda[j] << endl;

                        while (continuar){                                                                  //Pensar Cerdo Codicioso
                            rlutil::locate(21, 19);
                            cout << "¿Desea continuar ronda? (S/N) " << endl;
                            rlutil::locate(21, 20);
                            cin >> continuarRonda;

                            if ((continuarRonda == 'S')||(continuarRonda == 's')){
                                continuar = false;
                            }
                            else{
                                if((continuarRonda == 'N')||(continuarRonda == 'n')){
                                    continuar = false;
                                    seguirTurno = false;
                                }
                                else{
                                    rlutil::locate(21, 22);
                                    cout << "Opción no válida." << endl;
                                    rlutil::locate(21, 24);
                                    system ("pause");
                                    system("cls");

                                    interfazRondas (jugadores, j, i, vTrufasTotales, contadorTiradas);      //Cambiar en la parte gráfica
                                    mostrar2Dados (vDados, dados);                                          //Cambiar en la parte gráfica
                                }
                            }
                        }

                    break;

                    case 2:                                   //Caso 2, dos dados, no as e iguales.
                        rlutil::locate(21, 17);
                        cout << "Sumar oink. Vuelve a tirar." << endl; /////////////////////////////////////////////////////////////////////////////////

                        vTrufasPorRonda[j] += vDados[0]*4;    //Probar
                        vOinks [j] ++;                        //Mostrar al final
                        rlutil::locate(21, 19);
                        system("pause");

                    break;

                    case 3:
                        rlutil::locate(21, 17);
                        cout << "Perdes el turno" << endl;
                        seguirTurno = false;
                        vTrufasPorRonda [j] = 0;
                        rlutil::locate(21, 19);
                        system("pause");

                    break;

                    case 4:
                        rlutil::locate(21, 17);
                        cout << "Te caiste en el barro." << endl;
                        seguirTurno = false;
                        rlutil::locate(21, 19);
                        system("pause");
                        dados = 3;
                        vTrufasPorRonda [j] = 0;
                        vTrufasTotales[j] = 0;
                    break;

                    case 5:
                        for (int i = 0; i < dados; i++){
                            vTrufasPorRonda[j] += vDados[i];
                        }
                        rlutil::locate(21, 17);
                        cout << "Sumaste " << vTrufasPorRonda[j] << endl;

                        while (continuar){                                                                  //Pensar Cerdo Codicioso
                            rlutil::locate(21, 19);
                            cout << "¿Desea continuar ronda? (S/N) " << endl;
                            rlutil::locate(21, 20);
                            cin >> continuarRonda;

                            if ((continuarRonda == 'S')||(continuarRonda == 's')){
                                continuar = false;
                            }
                            else{
                                if((continuarRonda == 'N')||(continuarRonda == 'n')){
                                    continuar = false;
                                    seguirTurno = false;
                                }
                                else{
                                    rlutil::locate(21, 22);
                                    cout << "Opción no válida." << endl;
                                    rlutil::locate(21, 24);
                                    system ("pause");
                                    system("cls");
                                    interfazRondas (jugadores, j, i, vTrufasTotales, contadorTiradas);      //Cambiar en la parte gráfica
                                    mostrar2Dados (vDados, dados);                                          //Cambiar en la parte gráfica
                                }
                            }
                        }

                    break;

                    case 6:
                        rlutil::locate(21, 17);
                        cout << "Sumar oink. Vuelve a tirar." << endl; /////////////////////////////////////////////////////////////////////////////////

                        vTrufasPorRonda[j] += vDados[0]*6;
                        vOinks [j] ++;                        //Mostrar al final
                        rlutil::locate(21, 19);
                        system("pause");

                    break;

                    case 7:
                        rlutil::locate(21, 17);
                        cout << "Perdes el turno. No sumas trufas." << endl;
                        seguirTurno = false;
                        vTrufasPorRonda[j] = 0;
                        rlutil::locate(21, 19);
                        system("pause");

                    break;

                    case 8:
                        rlutil::locate(21, 17);
                        cout << "Te caiste en el barro, perdes el turno y todas las trufas, y se la sumas al otro chancho." << endl;
                        seguirTurno = false;
                        rlutil::locate(21, 19);
                        system("pause");
                        if (j==0){
                            vTrufasPorRonda[1] += vTrufasPorRonda[j] + vTrufasTotales[j];
                        }
                        else {
                            vTrufasPorRonda[0] += vTrufasPorRonda[j] + vTrufasTotales[j];
                        }
                        vTrufasPorRonda[j] = 0;
                        vTrufasTotales[j] = 0;

                    break;

                    case 9:
                        rlutil::locate(21, 17);
                        cout << "Perdes el turno y todas las trufas acumuladas." << endl;
                        seguirTurno = false;
                        rlutil::locate(21, 19);
                        system("pause");
                        vTrufasPorRonda[j] = 0;
                        vTrufasTotales[j] = 0;

                }
            }
            vTrufasTotales[j] += vTrufasPorRonda[j];


            if (contadorTiradas>mayorTiradas){
                mayorTiradas = contadorTiradas;
                cerdito = j;
                cerditoEmpatado = 0;
            }
            else {
                if (contadorTiradas == mayorTiradas){
                    cerditoEmpatado = 1;
                }
            }

            vTrufasPorRonda[j]=0;
            contadorTiradas = 0;
            rlutil::locate(21, 20);
            system("pause");
            if ((vTrufasTotales[0]>50)&&(vTrufasTotales[1]>50)){
                dados = 3;
            }
        }
    }
}

void inicializarVector (int v[], int dados){
    for(int i = 0; i < dados; i++){
        v[i] = 0;
    }
}

bool buscasAs(int v[], int dados){
    for (int i = 0; i<dados; i++){
        if (v[i]==1){
            return false;
        }
    }
}

bool dadosDistintos (int v[], int dados){
    if (dados == 2){
        if (v[0] == v [1]){
            return false;
        }
    }
    else {
        if ((v[0] == v [1])&&(v[1] == v[2])){
            return false;
        }
    }
}

bool tresDadosDosAses(int dados, int vDados[]){                                                                //Devolvemos un false
    if (dados == 3){
        if (((vDados[0]==1)&&(vDados[1]==1))||((vDados[0]==1)&&(vDados[2]==1))||((vDados[1]==1)&&(vDados[2]==1))){
            return false;
        }
    }
}

int opcion(int dados, bool asesNo, bool distintos, bool noTresDadosDosAses){    //Realizar caso en que sean 3 dados y salgan 2 as.
    if(dados == 2){
        if(asesNo){
            if (distintos){
                return 1;                       //2 dados, no as distintos - Preguntar.
            }
            else{
                return 2;                       //2 dados, no as e iguales - Oink, vuelve a tirar.
            }
        }
        else {
            if (distintos){
                return 3;                       //2 dados, as y distintos - Pierde turno.
            }
            else {
                return 4;                       //2 dados, as e iguales - Barro.
            }
        }
    }
    else{
        if(asesNo){
            if(distintos){
                return 5;                       //3 dados, no as distintos - Preguntar.
            }
            else{
                return 6;                       //3 dados, no as e iguales - Oink, vuelve a tirar.
            }
        }
        else{
            if (distintos){
                if (noTresDadosDosAses){
                    return 7;                   //3 dados, dos ases
                }
                else {
                    return 9;                   //3 dados, un as y distintos - Pierde turno.
                }
            }
            else {
                return 8;                       //3 dados, todos AS -  Pierde turno, pierde trufas y se las da al otro jugador.
            }
        }
    }
}


void calcularResultados (string jugadores[], int &cerditoEmpatado, int &cerdito, int vOinks[], int vTrufasTotales[], int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego){
    system("cls");
    int ganador = 0;
    primerJuego++;
    const int jug = 2;
    int puntosVictoria [jug] = {};
    int cada50Trufas [jug] ={};
    int pdv = 0;

    if (vTrufasTotales[0]>vTrufasTotales[1]){
        puntosVictoria[0]+=5;
        pdv = 0;
    }
    else {
        if (vTrufasTotales[1]>vTrufasTotales[0]){
            puntosVictoria[1]+=5;
            pdv = 1;
        }
        else {
            puntosVictoria[0]+=5;
            puntosVictoria[1]+=5;
            pdv = 2;
        }
    }
    for (int i = 0; i < jug; i++){
        rlutil::locate(45, 5);
        cada50Trufas[i] = vTrufasTotales[i]/50;
        puntosVictoria[i]+=cada50Trufas[i];
    }
    for (int j = 0; j < jug; j++){
        puntosVictoria[j] += vOinks[j]*2;
    }
    if (cerditoEmpatado == 1){
        puntosVictoria[0]+=3;
        puntosVictoria[1]+=3;
    }
    else {
        puntosVictoria[cerdito]+=3;
    }


    mostrarTitulo();
    rlutil::locate(21, 5);
    cout<<"HITO";
    rlutil::locate(20, 6);
    cout<<"---------------------------------------------------------------------------------------------------------";

    //

    rlutil::locate(45, 5);
    cout<<jugadores[0];
    rlutil::locate(75, 5);
    cout<<jugadores[1];

    //

    rlutil::locate(21, 7);
    cout<<"Más trufas en total";
    if(pdv==0||pdv==2){
        rlutil::locate(45, 7);
        cout<<"5 PDV ("<<vTrufasTotales[0]<<" trufas)";
    }else{
        rlutil::locate(45, 7);
        cout<<"0 PDV ("<<vTrufasTotales[0]<<" trufas)";
    }
    if(pdv==2||pdv==1){
        rlutil::locate(75, 7);
        cout<<"5 PDV ("<<vTrufasTotales[1]<<" trufas)";
    }else{
        rlutil::locate(75, 7);
        cout<<"0 PDV ("<<vTrufasTotales[1]<<" trufas)";
    }


    //

   rlutil::locate(21, 8);
   cout<<"Cada 50 trufas ";
   rlutil::locate(45, 8);
   cout<<cada50Trufas[0]<< " PDV (" << cada50Trufas[0]*50 << " trufas)";

   rlutil::locate(75, 8);
   cout<<cada50Trufas[1]<< " PDV (" << cada50Trufas[1]*50 << " trufas)";

   //

   rlutil::locate(21, 9);
   cout<<"Oinks";
   rlutil::locate(45, 9);
   cout<<vOinks[0]*2<<" PDV ("<<vOinks[0]<<" Oinks)";
   rlutil::locate(75, 9);
   cout<<vOinks[1]*2<<" PDV ("<<vOinks[1]<<" Oinks)";

   //

    rlutil::locate(21, 10);
    cout<<"Cerdo codicioso";

    if (cerditoEmpatado == 1){
    rlutil::locate(45, 10);
    cout<<"3 PDV";
    rlutil::locate(75, 10);
    cout<<"3 PDV";
    }
    else {
        if(cerdito == 0){
            rlutil::locate(45, 10);
            cout<<"3 PDV";
            rlutil::locate(75, 10);
            cout<<"0 PDV";
        }
        else {
            rlutil::locate(45, 10);
        cout<<"0 PDV";
        rlutil::locate(75, 10);
        cout<<"3 PDV";
        }
    }




    rlutil::locate(20, 12);
    cout<<"---------------------------------------------------------------------------------------------------------";

    //
    rlutil::locate(21, 13);
    cout<<"TOTAL:";
    rlutil::locate(45, 13);
    cout<<puntosVictoria[0]<<" PDV";
    rlutil::locate(75, 13);
    cout<<puntosVictoria[1]<<" PDV";

    //
    if (puntosVictoria[0]>puntosVictoria[1]){
        rlutil::locate(21, 15);
        cout << "GANADOR: " << jugadores[0] << " con " << puntosVictoria[0] << " PDV.";
        ganador = 0;
    }
    else{
        if (puntosVictoria[1]>puntosVictoria[0]){
        rlutil::locate(21, 15);
        cout << "GANADOR: " << jugadores[1] << " con " << puntosVictoria[1] << " PDV.";
        ganador = 1;
        }
        else {
            rlutil::locate(21, 15);
            cout << "Ambos Cerditos son los ganadores con " << puntosVictoria[0] << " PDV." << endl;
        }
    }
    if((primerJuego == 1)||(puntosVictoria[ganador]>vPuntuacionMaxima[0])){
        vPuntuacionMaxima[0] = puntosVictoria[ganador];
        vNombreMaxima[0] = jugadores[ganador];
    }
}

void menuPrueba(int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego){
    int dados = 2;
    int vDados[dados] = {};
    int cerdito = 0, cerditoEmpatado = 0;
    int vOinks[2] = {};
    int vTrufasTotales [2] = {};
    char jugador1[30];
    char jugador2[30];
    string jugadores [2];                                        //
    registrarJugador(jugador1, jugador2);
    quienArrancaPrueba(jugador1, jugador2, jugadores, dados, vDados);
    rlutil::locate(21, 25);
    system("pause");
    rondasPrueba(jugadores, dados, cerdito, vOinks, vTrufasTotales, cerditoEmpatado, vDados);
    calcularResultados (jugadores, cerditoEmpatado, cerdito, vOinks, vTrufasTotales, vPuntuacionMaxima, vNombreMaxima, primerJuego);
    rlutil::locate(21, 20);
    system("pause");
}

void quienArrancaPrueba(char jugador1[], char jugador2[], string jugadores [], int dados,int vDados[]){
    int vjm1[2], vjm2[2], vdp[2];
    bool empate = true;
    while (empate){
        system("cls");
        mostrarTitulo();
        rlutil::locate(51, 8);
        cout << "Se tiran los dados para saber quien comienza: " << endl << endl;
        ingresarDados(vDados, dados);

        for(int pasar = 0; pasar<dados; pasar++){
            vdp [pasar] = vDados[pasar];
        }

        mostrarTitulo();
        rlutil::locate(51, 8);
        cout << "Se tiran los dados para saber quien comienza: " << endl << endl;

        rlutil::locate(21, 10);
        cout << "Dados del jugador " << jugador1 << ": " << endl;

        mostrarDado1(vDados, dados);

        sumayMaximo(vDados, vjm1);
        rlutil::locate(21, 20);
        cout << "Suman " << vjm1[0] << " y el máximo es " << vjm1 [1] << endl << endl;

        ingresarDados(vDados, dados); ////////////////////////

        mostrarTitulo();
        rlutil::locate(51, 8);
        cout << "Se tiran los dados para saber quien comienza: " << endl << endl;

        rlutil::locate(21, 10);
        cout << "Dados del jugador " << jugador1 << ": " << endl;

        mostrarDado1(vdp, dados);

        rlutil::locate(21, 20);
        cout << "Suman " << vjm1[0] << " y el máximo es " << vjm1 [1] << endl << endl;

        rlutil::locate(106, 10);
        cout << "Dados del jugador " << jugador2 << ": " << endl;
        mostrarDado2(vDados, dados);


        sumayMaximo(vDados, vjm2);
        rlutil::locate(106, 20);
        cout << "Suman " << vjm2[0] << " y el máximo es " << vjm2 [1] << endl << endl;

        if (vjm1[0]>vjm2[0]){
            rlutil::locate(57, 22);
            cout << "Empieza el jugador " << jugador1 << "." << endl << endl << endl;
            empate = false;
            jugadores[0] = jugador1;
            jugadores[1] = jugador2;
        }
        else {
            if (vjm1[0]<vjm2[0]){
                rlutil::locate(57, 22);
                cout << "Empieza el jugador " << jugador2 << "." << endl << endl << endl;
                empate = false;
                jugadores[0] = jugador2;
                jugadores[1] = jugador1;
            }
            else {
                if(vjm1[1]>vjm2[1]){
                    rlutil::locate(57, 22);
                    cout << "Empieza el jugador " << jugador1 << "." << endl << endl << endl;
                    empate = false;
                    jugadores[0] = jugador1;
                    jugadores[1] = jugador2;
                }
                else {
                    if (vjm1[1]<vjm2[1]){
                        rlutil::locate(57, 22);
                        cout << "Empieza el jugador " << jugador2 << "." << endl << endl << endl;
                        empate = false;
                        jugadores[0] = jugador2;
                        jugadores[1] = jugador1;
                    }
                    else {
                        rlutil::locate(57, 22);
                        cout << "Hubo empate, se vuelven a tirar los dados." << endl << endl << endl;
                        rlutil::locate(57, 24);
                        system("pause");
                    }
                }
            }
        }
    }
}

void ingresarDados(int vDados[], int dados){
    int dado;
    for(int i =0; i<dados; i++){
        bool campo = true;
        while(campo){
            cout << endl << endl << "Ingresa dado " << i+1 << " entre el 1 y el 6: " << endl;
            cin >> dado;
            if(dado<7&&dado>0){
                vDados[i] = dado;
                campo = false;
            }
            else{
                cout << "Dato no permitido." << endl;
            }
        }
    }
    system("cls");
}

void rondasPrueba(string jugadores[], int dados, int &cerdito, int vOinks[],int vTrufasTotales [], int &cerditoEmpatado, int vDados[]){
    const int rondas = 5;
    const int j12 = 2;                                         //Cantidad de jugadores
    char continuarRonda;
    int vTrufasPorRonda[j12] = {};
    int contadorTiradas = 0, mayorTiradas = 0;
    for (int i = 0; i<rondas ; i++){                           //Rondas
        for (int j = 0; j<j12; j++){
            bool seguirTurno = true;
            while (seguirTurno){                               //Turnos
                bool continuar = true;
                system("cls");
                contadorTiradas++;
                interfazRondas (jugadores, j, i, vTrufasTotales, contadorTiradas);
                inicializarVector (vDados, dados);
                ingresarDados (vDados, dados);
                interfazRondas (jugadores, j, i, vTrufasTotales, contadorTiradas);
                mostrar2Dados (vDados, dados);

                bool asesNo = buscasAs(vDados, dados);

                bool distintos = dadosDistintos (vDados, dados);

                bool noTresDadosDosAses = tresDadosDosAses (dados, vDados);

                int op = opcion(dados, asesNo, distintos, noTresDadosDosAses);

                switch (op){                                  //Caso 1, dos dados, no as y distintos. Caso 2, dos dados, no as e iguales. Caso 3, dos dados distintos y as. Caso 4, dos dados igual y as

                    case 1:                                   //Caso 1, dos dados, no as y distintos. Agregar contador para saber cuántas rondas hizo.
                        for (int k = 0; k < dados; k++){
                            vTrufasPorRonda[j] += vDados[k];
                        }
                        rlutil::locate(21, 17);
                        cout << "Sumaste " << vTrufasPorRonda[j] << endl;

                        while (continuar){
                            rlutil::locate(21, 19);                                      //Pensar Cerdo Codicioso
                            cout << "¿Desea continuar ronda? (S/N) " << endl;
                            rlutil::locate(21, 20);
                            cin >> continuarRonda;

                            if ((continuarRonda == 'S')||(continuarRonda == 's')){
                                continuar = false;
                            }
                            else{
                                if((continuarRonda == 'N')||(continuarRonda == 'n')){
                                    continuar = false;
                                    seguirTurno = false;
                                }
                                else{
                                    rlutil::locate(21, 22);
                                    cout << "Opción no válida." << endl;
                                    rlutil::locate(21, 24);
                                    system ("pause");
                                    system("cls");

                                    interfazRondas (jugadores, j, i, vTrufasTotales, contadorTiradas);      //Cambiar en la parte gráfica
                                    mostrar2Dados (vDados, dados);                                          //Cambiar en la parte gráfica
                                }
                            }
                        }

                    break;

                    case 2:                                   //Caso 2, dos dados, no as e iguales.
                        rlutil::locate(21, 17);
                        cout << "Sumar oink. Vuelve a tirar." << endl; /////////////////////////////////////////////////////////////////////////////////

                        vTrufasPorRonda[j] += vDados[0]*4;    //Probar
                        vOinks [j] ++;                        //Mostrar al final
                        rlutil::locate(21, 19);
                        system("pause");

                    break;

                    case 3:
                        rlutil::locate(21, 17);
                        cout << "Perdes el turno" << endl;
                        seguirTurno = false;
                        vTrufasPorRonda [j] = 0;
                        rlutil::locate(21, 19);
                        system("pause");

                    break;

                    case 4:
                        rlutil::locate(21, 17);
                        cout << "Te caiste en el barro." << endl;
                        seguirTurno = false;
                        rlutil::locate(21, 19);
                        system("pause");
                        dados = 3;
                        vTrufasPorRonda [j] = 0;
                        vTrufasTotales[j] = 0;
                    break;

                    case 5:
                        for (int i = 0; i < dados; i++){
                            vTrufasPorRonda[j] += vDados[i];
                        }
                        rlutil::locate(21, 17);
                        cout << "Sumaste " << vTrufasPorRonda[j] << endl;

                        while (continuar){                                                                  //Pensar Cerdo Codicioso
                            rlutil::locate(21, 19);
                            cout << "¿Desea continuar ronda? (S/N) " << endl;
                            rlutil::locate(21, 20);
                            cin >> continuarRonda;

                            if ((continuarRonda == 'S')||(continuarRonda == 's')){
                                continuar = false;
                            }
                            else{
                                if((continuarRonda == 'N')||(continuarRonda == 'n')){
                                    continuar = false;
                                    seguirTurno = false;
                                }
                                else{
                                    rlutil::locate(21, 22);
                                    cout << "Opción no válida." << endl;
                                    rlutil::locate(21, 24);
                                    system ("pause");
                                    system("cls");
                                    interfazRondas (jugadores, j, i, vTrufasTotales, contadorTiradas);              //Cambiar en la parte gráfica
                                    mostrar2Dados (vDados, dados);                                          //Cambiar en la parte gráfica
                                }
                            }
                        }

                    break;

                    case 6:
                        rlutil::locate(21, 17);
                        cout << "Sumar oink. Vuelve a tirar." << endl; /////////////////////////////////////////////////////////////////////////////////

                        vTrufasPorRonda[j] += vDados[0]*6;
                        vOinks [j] ++;                        //Mostrar al final
                        rlutil::locate(21, 19);
                        system("pause");

                    break;

                    case 7:
                        rlutil::locate(21, 17);
                        cout << "Perdes el turno. No sumas trufas." << endl;
                        seguirTurno = false;
                        vTrufasPorRonda[j] = 0;
                        rlutil::locate(21, 19);
                        system("pause");

                    break;

                    case 8:
                        rlutil::locate(21, 17);
                        cout << "Te caiste en el barro, perdes el turno y todas las trufas, y se la sumas al otro chancho." << endl;
                        seguirTurno = false;
                        rlutil::locate(21, 19);
                        system("pause");
                        if (j==0){
                            vTrufasPorRonda[1] += vTrufasPorRonda[j] + vTrufasTotales[j];
                        }
                        else {
                            vTrufasPorRonda[0] += vTrufasPorRonda[j] + vTrufasTotales[j];
                        }
                        vTrufasPorRonda[j] = 0;
                        vTrufasTotales[j] = 0;

                    break;

                    case 9:
                        rlutil::locate(21, 17);
                        cout << "Perdes el turno y todas las trufas acumuladas." << endl;
                        seguirTurno = false;
                        rlutil::locate(21, 19);
                        system("pause");
                        vTrufasPorRonda[j] = 0;
                        vTrufasTotales[j] = 0;

                }
            }
            vTrufasTotales[j] += vTrufasPorRonda[j];


            if (contadorTiradas>mayorTiradas){
                mayorTiradas = contadorTiradas;
                cerdito = j;
                cerditoEmpatado = 0;
            }
            else {
                if (contadorTiradas == mayorTiradas){
                    cerditoEmpatado = 1;
                }
            }
            vTrufasPorRonda[j]=0;
            contadorTiradas = 0;
            rlutil::locate(21, 20);
            system("pause");
            if ((vTrufasTotales[0]>50)&&(vTrufasTotales[1]>50)){
                dados = 3;
            }
        }
    }
}

void interfazRondas (string jugadores [], int j, int i, int vTrufasTotales[], int contadorTiradas){

    //

    rlutil::locate(51, 2);
    cout << "                El Gran Cerdo                  " << endl;
    rlutil::locate(20, 4);
    cout << "---------------------------------------------------------------------------------------------------------" << endl;

    //

    rlutil::locate(66, 6);
    cout<<"Ronda N°: "<<i+1<<endl;

    //

    rlutil::locate(66, 7);
    cout<<"Turno de: "<<jugadores[j]<<endl;

    //

    rlutil::locate(21, 6);
    cout<<"Jugador "<<jugadores[0]<<endl;

    //

    rlutil::locate(106, 6);
    cout<<"Jugador "<<jugadores[1]<<endl;

    //

    rlutil::locate(21, 8);
    cout<<"Trufas: "<<vTrufasTotales[0];

    //

    rlutil::locate(106, 8);
    cout<<"Trufas: "<<vTrufasTotales[1];

    //

    rlutil::locate(20,9 );
    cout<<"---------------------------------------------------------------------------------------------------------";

    //
    rlutil::locate(62, 4);
    cout<<"|";
    rlutil::locate(62, 5);
    cout<<"|";
    rlutil::locate(62, 6);
    cout<<"|";
    rlutil::locate(62, 7);
    cout<<"|";
    rlutil::locate(62, 8);
    cout<<"|";
    rlutil::locate(62, 9);
    cout<<"|";

    //

    rlutil::locate(84, 4);
    cout<<"|";
    rlutil::locate(84, 5);
    cout<<"|";
    rlutil::locate(84, 6);
    cout<<"|";
    rlutil::locate(84, 7);
    cout<<"|";
    rlutil::locate(84, 8);
    cout<<"|";
    rlutil::locate(84, 9);
    cout<<"|";

    //

    rlutil::locate(66, 8);
    cout << "Tiradas: "<< contadorTiradas <<endl;


}

