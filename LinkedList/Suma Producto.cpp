/*
Implemente la función public List<Integer> sumaProducto(List<Integer> A, List<Integer> B); que recibe dos listas A y B, con las cuales realiza operaciones de producto y suma, cuyos resultados van a formar parte de una tercera lista a retornar.

Ejemplo: Sean las listas A y B

A [2] -> [3] -> [1] -> [2] -> [4]
B [3] -> [0] -> [2] -> [1] -> [4]

Operaciones a realizar:

Nodo 1: 2*3 + 2*0 + 2*2 + 2*1 + 2*4 = 20
Nodo 2: 3*0 + 3*2 + 3*1 + 3*4 = 21
Nodo 3: 1*2 + 1*1 + 1*4 = 7
Nodo 4: 2*1 + 2*4 = 10
Nodo 5: 4*4 = 16

Resultado de SumaProducto:
C [20] -> [21] -> [7] -> [10] -> [16]

Nota: Asuma que A y B son de iguales dimensiones.
*/

#include <iostream>
#include "../TDAs/LinkedList(S).h"

using namespace std;

LinkedList<int> sumaProducto(LinkedList<int>&, LinkedList<int>&);

int main(){
	
	LinkedList<int> A;
	LinkedList<int> B;
	
	A.addLast(2);
	A.addLast(3);
	A.addLast(1);
	A.addLast(2);
	A.addLast(4);
	
	B.addLast(3);
	B.addLast(0);
	B.addLast(2);
	B.addLast(1);
	B.addLast(4);
	
	cout<<"Lista A: "<<A.toString()<<endl;
	cout<<"Lista B: "<<B.toString()<<endl;
	cout<<"\n Resultado: "<<sumaProducto(A,B).toString()<<endl;
	
	return 0;
}

LinkedList<int> sumaProducto(LinkedList<int>& A, LinkedList<int>& B){
	
	LinkedList<int> resultado;
	int sumaB = 0;
	
	for(int i = A.size()-1; i>=0; i--){
		sumaB += B.get(i);
		resultado.addFirst(A.get(i)*sumaB);
	}
	
	return resultado;
	
}
