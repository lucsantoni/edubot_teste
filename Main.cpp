#include <iostream>
#include "libs/EdubotLib.hpp"
#define VELO 0.8

using namespace std; // para evitar de escrever std:: antes de cada cout, string, etc

void Quadrado(EdubotLib *edubotLib) { // funcao para fazer o robo andar em um quadrado
    for (int i = 0; i < 4; i++) {
        edubotLib->move(VELO);
        edubotLib->sleepMilliseconds(1000);

        edubotLib->stop();
        edubotLib->sleepMilliseconds(200);

        edubotLib->rotate(90);
        edubotLib->sleepMilliseconds(1500);
    }
}

void LerSensores(EdubotLib *edubotLib)  {
    double sonar[7]; // array de sensores sonares

    for (int i = 0; i < 7; i++) { // para cada um dos 7 sensores sonares, pegamos a leitura e imprimimos na tela
        sonar[i] = edubotLib->getSonar(i); // a funcao getSonar retorna um valor do tipo double, ou seja, um numero real, que representa a distancia medida pelo sensor em metros

        cout << "S" << i << ": " // imprime o n?mero do sensor
             << sonar[i]         // imprime a leitura do sensor
             << "m, ";           // imprime a unidade (metros)
    }

    cout << endl; // imprime uma quebra de linha

    bool bumper[4]; // array de sensores de contato (bumpers)

    for (int i = 0; i < 4; i++) {  // para cada um dos 4 sensores de contato, pegamos a leitura e imprimimos na tela
        bumper[i] = edubotLib->getBumper(i); // a funcao getBumper retorna um valor booleano, ou seja, true ou false

        cout << "B" << i << ": "               // imprime o numero do sensor (bumber)
             << (bumper[i] ? "true" : "false") // imprime a leitura do sensor
             << ", ";
    }

    cout << endl;

    double x = edubotLib->getX();         // a funcao getX retorna a posicao x do robo em metros
    double y = edubotLib->getY();         // a funcao getY retorna a posicao y do robo em metros
    double theta = edubotLib->getTheta(); // a funcao getTheta retorna a orientacao do robo em graus

    cout << "X: " << x
         << " Y: " << y
         << " Theta: " << theta
         << endl;
}

int main(void)  {

    EdubotLib *edubotLib = new EdubotLib(); // "cria" o robo

    int numQuadrados = 5;

    // conecta ao robo, se der erro ele encerra
    if (!edubotLib->connect())  {
        cout << "Nao foi possivel conectar ao robo!" << endl;
        return 0;
    }

    cout << "Conectado!" << endl;
    cout << "TESTE" << endl;

    while (edubotLib->isConnected())    {

        LerSensores(edubotLib);

        while (edubotLib->sonar[3] > 0.2) { // enquanto o sonar da frente (sonar 3) estiver medindo uma distancia maior que 20 cm
            edubotLib->move(VELO * 0.75);
            edubotLib->sleepMilliseconds(100);
        }

        // to do

        for (int i = 0; i < numQuadrados; i++)  {

            cout << "ENTREI NO FOR" << endl;
            Quadrado(edubotLib);

            edubotLib->move(VELO);
            edubotLib->sleepMilliseconds(1500);

            edubotLib->stop();
            edubotLib->sleepMilliseconds(500);
        }

        cout << "SAI DO FOR" << endl;

        edubotLib->stop();       // para o robo
        edubotLib->disconnect(); // desconecta do robo
    }

    return 0;
}