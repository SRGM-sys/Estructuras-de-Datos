/*
public int[] twoSum(ArrayList<Integer> nums, int target): Este método recibe un ArrayList de números enteros nums 
y un número entero target. El objetivo es encontrar dos elementos del arreglo cuya suma  sea igual a target y 
retornar sus índices dentro del arreglo. Por ejemplo, si el ArrayList [2, 3, 4] invoca al método con target = 6,
el resultado sería [0, 2], porque nums[0] + nums[2] = 2 + 4 = 6.
*/

#include<iostream>
#include "../TDAs/ArrayList.h"

using namespace std;

ArrayList<int> twoSum(ArrayList<int>&, int);
ArrayList<int> aux(ArrayList<int>&, int, int, int);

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
}

ArrayList<int> twoSum(ArrayList<int>& nums, int target){
	// La lista mínimo debe tener 2 elementos
	if(nums.size() < 2) return ArrayList<int>(); // Retornamos un array vacío
	return aux(nums, target, 0, 1);
}

ArrayList<int> aux(ArrayList<int>& nums, int target, int i, int j){
	// i: El recorrido externo
	// j: El recorrido interno
	
	// Caso 1: El recorrido externo termina
	if(i >= nums.size()-1) return ArrayList<int>();
	
	// Caso 2: El recorrido interno termina
	if(j >= nums.size()) return aux(nums, target, i+1, i+2);
	
	// Caso 3: Hacen Match
	if( (nums.get(i) + nums.get(j)) == target) {
		ArrayList<int> resultado;
		resultado.addLast(i);
		resultado.addLast(j);
		return resultado;
	}
	// Caso 4: No hacen Match
	else if(j < nums.size()){
		return aux(nums, target, i, j+1);
	}
	
	
	return ArrayList<int>();
	
}