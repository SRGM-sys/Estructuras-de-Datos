/*
public static LinkedList<Integer>[] dividirLanzamientos (LinkedList<Integer> lista):
En una plataforma de juegos de mesa en línea, se está registrando una partida del juego de dados "Yahtzee" entre 
tres jugadores distintos p1, p2 y p3. El motor del juego guarda todos los resultados de los dados de forma 
secuencial y cronológica en una única lista plana. La estructura sigue un orden rotativo estricto: el primer 
lanzamiento pertenece a p1, el segundo a p2, el tercero a p3, el cuarto vuelve a ser de p1, y así sucesivamente 
hasta el final de la partida. Para poder desplegar el panel de analíticas individuales al terminar el juego, 
el sistema requiere un módulo de procesamiento de datos rápido y optimizado que logre segmentar esta lista 
masiva en los registros independientes de cada jugador mediante una sola lectura de los datos.

Implemente el método dividirLanzamientos, el cual recibe la lista unificada de tiros, organiza los 
resultados en tres listas enlazadas independientes (una para cada jugador) y finalmente devuelve un arreglo de 
tamaño 3 (LinkedList[]) que contiene dichas listas en el orden correspondiente al jugador.

Restricción de Rendimiento: El volumen de datos de las partidas globales es masivo. Por lo tanto, el algoritmo
debe estar optimizado para procesar los datos de manera lineal, logrando estrictamente un tiempo de ejecución
de O(n) (donde n es el número total de lanzamientos). No se permiten soluciones cuadráticas o de múltiples
pasadas innecesarias.

Ejemplo de Ejecución:
Lista unificada de entrada (Secuencia p1, p2, p3, ... ): [3, 5, 2, 6, 1, 4, 3, 3, 3]
Llamada: LinkedList<Integer>[] resultado = dividirLanzamientos(lista);
Resultado devuelto:
Un arreglo donde:
resultado[0] (Jugador 1) -> [3, 6, 3]
resultado[1] (Jugador 2) -> [5, 1, 3]
resultado[2] (Jugador 3) -> [2, 4, 3]
*/

#include <iostream>
#include "../TDAs/LinkedList(S).h"

using namespace std;

LinkedList<int>* dividirLanzamientos(LinkedList<int>&);

int main(){
	LinkedList<int> lista;
	
	// Ejemplo del enunciado: [3, 5, 2, 6, 1, 4, 3, 3, 3]
	lista.addLast(3);
	lista.addLast(5);
	lista.addLast(2);
	lista.addLast(6);
	lista.addLast(1);
	lista.addLast(4);
	lista.addLast(3);
	lista.addLast(3);
	lista.addLast(3);
	
	cout << "Lista original: " << lista.toString() << endl << endl;
	
	LinkedList<int>* resultado = dividirLanzamientos(lista);
	
	cout << "resultado[0] (Jugador 1): " << resultado[0].toString() << endl;
	cout << "resultado[1] (Jugador 2): " << resultado[1].toString() << endl;
	cout << "resultado[2] (Jugador 3): " << resultado[2].toString() << endl;
	
	// Liberar la memoria del arreglo dinámico
	delete[] resultado;
	
	return 0;
}

LinkedList<int>* dividirLanzamientos(LinkedList<int>& lista){
	LinkedList<int>* resultado = new LinkedList<int>[3];

	int i = 0;
	while(!lista.isEmpty()){
		resultado[i%3].addLast(lista.removeFirst());
		i++;
	}
	
	return resultado;

}

// Hola, k hace
