/* public void replace(ArrayList<E>& lista, E oldElement, E newElement): En un sistema de inventario de 
productos, este método permite reemplazar todas las apariciones de un producto descontinuado por uno 
nuevo dentro de la lista actual. 
Su objetivo es mantener actualizada la información de los productos disponibles en el sistema. 

Ejemplo:
Entrada: [“Laptop”, “Mouse”, “Laptop”, “Teclado”] || oldElement = “Laptop” y newElement = “Tablet”
Resultado: [“Tablet”, ”Mouse”, ”Tablet”, ”Teclado”]
*/

#include<iostream>
#include<string>   //Esto es por si se trabaja con strings
#include "../TDAs/ArrayList.h"

using namespace std;

template <typename E>
void replace(ArrayList<E>&, const E&, const E&);

int main(){
	
	ArrayList<int> lista;
	lista.addLast(1);
	lista.addLast(2);
	lista.addLast(3);
	lista.addLast(2);
	
	cout<<"Lista original: "<<lista.toString()<<endl;
	replace(lista, 2, 5);
	cout<<"Lista modificada: "<<lista.toString()<<endl;
	
	return 0;
}

template <typename E>
void replace(ArrayList<E>& lista, const E& oldElement, const E& newElement){
	
	// Si la lista está vacía no se hace nada
	if(lista.isEmpty()) return;
	
	for(int i = 0; i < lista.size(); i++){
		E actual = lista.get(i);
		if(actual == oldElement){
			lista.set(i, newElement);
		}	
	}
}