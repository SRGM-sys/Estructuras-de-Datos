/*
Implemente la función public List<E> removeLastOcurrence(LinkedList<E> list, E obj) que, dada una lista con 
posibles elementos repetidos, remueva el último nodo que contiene a un elemento indicado. 
Como ejemplo ilustrativo, considere las siguientes listas de Personas:

L
[1] -> [2] -> [3] -> [4] -> [2] -> [5] -> [2] -> [6]

removeLastOcurrence(2)

L
[1] -> [2] -> [3] -> [4] -> [2] -> [5] -> [6]
*/

#include <iostream>
#include "../TDAs/LinkedList(S).h"

using namespace std;

template<typename E>
LinkedList<E>& removeLastOcurrence(LinkedList<E>&, const E&);

int main(){
	
	LinkedList<int> list;
	list.addLast(1);
	list.addLast(2);
	list.addLast(3);
	list.addLast(4);
	list.addLast(2);
	list.addLast(5);
	list.addLast(2);
	list.addLast(6);
	
	cout<<"Lista original: "<<list<<endl;
	cout<<"Lista modificada: "<<removeLastOcurrence(list,2)<<endl;
	
	
	return 0;
}

template<typename E>
LinkedList<E>& removeLastOcurrence(LinkedList<E>& list, const E& obj){
	if(list.isEmpty()) return list;
	
	int index = -1;
	
	for(int i = 0; i < list.size(); i++){
		E dato = list.get(i);
		if(dato == obj) index = i;
	}
	
	if(index != -1) list.remove(index);
	return list;
}