#ifndef FUNCIONES_H_INCLUDED
#define FUNCIONES_H_INCLUDED

void menuEstadisticas(int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego);
void menuCerditos();
void mostrarTitulo();
void interfazRondas (string jugadores [], int j, int i, int vTrufasTotales[], int contadorTiradas);
void subMenuJugar(int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego);
void menuJugar(int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego);

void menuPrueba(int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego);
void ingresarDados(int vDados[], int dados);
void quienArrancaPrueba(char jugador1[], char jugador2[], string jugadores [], int dados,int vDados[]);
void rondasPrueba(string jugadores[], int dados, int &cerdito, int vOinks[],int vTrufasTotales [], int &cerditoEmpatado, int vDados[]);


void sumayMaximo (int v[2], int vjm[2]);
void quienArranca(char jugador1[], char jugador2[], string jugadores [], int dados);
void tirar2Dados(int v[2], int dados);
void mostrar2Dados(int v[], int dados);
void registrarJugador(char jugador1[], char jugador2[]);
void mostrarDado1 (int v[], int dados);
void mostrarDado2 (int v[], int dados);

bool buscasAs(int v[], int dados);
void inicializarVector (int v[], int dados);
void rondas(string jugadores[], int dados, int &cerdito, int vOinks[], int vTrufasTotales [], int &cerditoEmpatado);
bool dadosDistintos (int v[], int dados);
int opcion(int dados, bool asesNo, bool distintos, bool noTresDadosDosAses);
bool tresDadosDosAses(int dados, int vDados[]);
void calcularResultados (string jugadores[], int &cerditoEmpatado, int &cerdito, int vOinks[], int vTrufasTotales[], int vPuntuacionMaxima[], string vNombreMaxima[], int &primerJuego);
#endif // FUNCIONES_H_INCLUDED
