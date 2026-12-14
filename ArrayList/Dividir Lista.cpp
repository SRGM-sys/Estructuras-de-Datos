/* public ArrayList<ArrayList<E>> splitQueue(ArrayList<E>& lista, int groupSize): En un sistema de logística 
de pasajeros, es necesario dividir una fila de personas en grupos de tamaño fijo para asignarlos a diferentes 
buses de transporte. Este método divide la lista actual en sublistas de tamaño groupSize y retorna una lista 
con dichos grupos. 

Ejemplo:
Entrada: [1, 2, 3, 4, 5, 6, 7] -> Resultado con groupSize = 3: [[1, 2, 3], [4, 5, 6], [7]]
*/

#include <iostream>
#include "../TDAs/ArrayList.h"

using namespace std;

template <typename E>
ArrayList<ArrayList<E>> splitQueue(ArrayList<E>&, const int&);

int main(){
	
	ArrayList<int> lista;
	
	lista.addLast(1);
	lista.addLast(2);
	lista.addLast(3);
	lista.addLast(4);
	lista.addLast(5);
	lista.addLast(6);
	lista.addLast(7);
	lista.addLast(8);
	
	cout<<"Lista original: "<<lista.toString()<<endl;
	cout<<"Lista modificada: "<<splitQueue(lista, 2).toString()<<endl;
	
	
	
	
	return 0;
}

template <typename E>
ArrayList<ArrayList<E>> splitQueue(ArrayList<E>& lista, const int& groupSize){
	
	ArrayList<ArrayList<E>> resultado;
	
	if(groupSize <= 0 || lista.isEmpty()) return resultado;
	
	ArrayList<E> aux;
	
	for(int i = 0; i < lista.size(); i++){
		E actual = lista.get(i);
		if(aux.size() == groupSize){
			resultado.addLast(aux);
			aux.clear();
		}
		aux.addLast(actual);
	}
	
	if(!aux.isEmpty()) resultado.addLast(aux);
	
	return resultado;
}