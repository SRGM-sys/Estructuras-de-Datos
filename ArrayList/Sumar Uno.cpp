/*
public ArrayList<Integer> plusOne(ArrayList<Integer> digits): Este método recibe un ArrayList de enteros digits 
que representa un número entero. Cada posición del arreglo corresponde a un dígito del número, ordenado de 
izquierda a derecha desde el dígito más significativo hasta el menos significativo. El método debe incrementar 
el número representado en una unidad y retornar el ArrayList resultante con los nuevos dígitos. Se puede asumir 
que el número no contiene ceros a la izquierda. Por ejemplo, si el ArrayList [1, 2, 3] se recibe como parámetro 
el resultado sería [1, 2, 4], ya que el arreglo representa el número 123 y al incrementarlo en uno se obtiene 124.
Otro ejemplo, si el ArrayList [9] invoca al método, el resultado sería [1, 0], debido a que el número 9 
incrementado en uno produce 10.
*/

#include<iostream>
#include "../TDAs/ArrayList.h"

using namespace std;

ArrayList<int> plusOne(ArrayList<int>&);

int main(){
	
	ArrayList<int> numeros;
	numeros.addLast(1);
	numeros.addLast(2);
	numeros.addLast(5);
	
	cout<<"A la lista: "<< numeros.toString()<<endl;
	cout<<"Se le sumo +1: "<< plusOne(numeros).toString()<<endl;
	
	return 0;
}

ArrayList<int> plusOne(ArrayList<int>& digits){
	if(digits.isEmpty()) return ArrayList<int>();
	
	ArrayList<int> resultado;
	bool acarreo = true;
	
	for(int i = digits.size()-1; i >= 0; i--){
		int actual = digits.get(i);
		
		if(acarreo){
			if(actual == 9){
				resultado.addFirst(0);
			} else{
				resultado.addFirst(actual+1);
				acarreo = false;
			}
		} else{
			resultado.addFirst(actual);
		}
	}
	
	if(acarreo) resultado.addFirst(1);
	
	return resultado;
}