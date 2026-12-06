/*
public int[] twoSum(ArrayList<Integer> nums, int target): Este método recibe un ArrayList de números enteros nums 
y un número entero target. El objetivo es encontrar dos elementos del arreglo cuya suma  sea igual a target y 
retornar sus índices dentro del arreglo. Por ejemplo, si el ArrayList [2, 3, 4] invoca al método con target = 6,
el resultado sería [0, 2], porque nums[0] + nums[2] = 2 + 4 = 6.
*/

// ARRAYLIST ESTA ORDENADA DE MENOR A MAYOR

#include<iostream>
#include "../TDAs/ArrayList.h"

using namespace std;

ArrayList<int> twoSum(ArrayList<int>&, int);

int main(){
	
	ArrayList<int> numeros;
	numeros.addLast(1);
	numeros.addLast(2);
	numeros.addLast(3);
	numeros.addLast(4);
	numeros.addLast(5);
	
	int target = 7;
	
	cout<<"Lista a analizar: "<<numeros.toString()<<endl;
	cout<<"Los indices de los numeros que suman "<<target<<" son: "<<twoSum(numeros,target).toString()<<endl;
	
	
	return 0;
	
	return 0;
}

ArrayList<int> twoSum(ArrayList<int>& nums, int target){
	if(nums.size() < 2 ) return ArrayList<int>();
	
	ArrayList<int> resultado;
	
	int izq = 0;
	int der = nums.size() - 1;
	
	while(izq < der){
		int sumaActual = nums.get(der) + nums.get(izq);
		if( sumaActual == target ){
			resultado.addLast(izq);
			resultado.addLast(der);
			return resultado;
		} else if(sumaActual < target){
			izq++;
		} else{
			der++;
		}
	}
	
	
	return ArrayList<int>();
	
}


