/* public bool isPalindrome(ArrayList<E>& lista): En un sistema de validación de secuencias, este método
permite verificar si una lista de elementos se lee igual de izquierda a derecha que de derecha a izquierda. 
Su propósito es identificar patrones simétricos utilizados en procesos de verificación de datos, 
reconocimiento de secuencias o análisis de estructuras repetitivas.

Ejemplo:
Entrada: [“A”, “B”, “C”, “B”, “A”]-> Resultado: true
*/

#include <iostream>
#include <string>
#include "../TDAs/ArrayList.h"

using namespace std;

template <typename E>
bool isPalindrome(const ArrayList<E>&);

template <typename E>
bool isPalindromeAux(const ArrayList<E>&, int, int);

int main(){
	
	ArrayList<string> lista;
	lista.addLast("A");
	lista.addLast("B");
	lista.addLast("C");
	lista.addLast("B");
	lista.addLast("A");
	
	cout<<"La lista: "<<lista.toString()<<endl;
	cout<<boolalpha;
	cout<<"Es palindromo: "<<isPalindrome(lista)<<endl;
	
	
	return 0;
}

template <typename E>
bool isPalindrome(const ArrayList<E>& lista){	
	return isPalindromeAux(lista, 0, lista.size()-1);
}

template <typename E>
bool isPalindromeAux(const ArrayList<E>& lista, int i, int j){
	
	// Caso base: Los índices chocan o se traspasan
	if(i >= j) return true;
	
	// Paso recursivo: Reisamos ambos extremos
	if(lista.get(i) == lista.get(j)) return isPalindromeAux(lista, i+1, j-1);
	
	return false;
}