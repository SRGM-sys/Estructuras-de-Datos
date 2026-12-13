/* public void moveLastToFirst(ArrayList<string>& lista): En un sistema de reproducción de videos, este método 
permite mover el último video de la lista al inicio de la cola de reproducción. Su propósito es dar prioridad 
al contenido agregado más recientemente, permitiendo que el usuario lo visualice primero. 

Ejemplo:
Entrada: [“Video1”, “Video2”, “Video3”, “Video4”] -> Resultado: [“Video4”, “Video1”,“Video2”, “Video3”]

*/

// Este ejercicio de aquí lo vamos a trabajar para cualquier tipo de dato, no solo con strings.
// Para ello usaré un Template

#include <iostream>
#include "../TDAs/ArrayList.h"

using namespace std;

template <typename E>
void moveLastToFirst(ArrayList<E>&);

int main(){
	
	ArrayList<int> lista;
	lista.addLast(1);
	lista.addLast(2);
	lista.addLast(3);
	lista.addLast(4);
	lista.addLast(5);
	
	cout<<"Lista original: "<<lista.toString()<<endl;
	moveLastToFirst(lista);
	cout<<"Lista modificada: "<<lista.toString()<<endl;
	
	
	return 0;
}

template <typename E>
void moveLastToFirst(ArrayList<E>& lista){
	// El método tiene sentido solo si tiene más de 1 elemento
	if(lista.size() <= 1) return;
	
	E element = lista.removeLast();
	lista.addFirst(element);
}