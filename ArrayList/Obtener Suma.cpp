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
	if(nums.size() < 2) return ArrayList<int>();
	
	ArrayList<int> resultado;
	// Voy a hacer un for aninado
	for(int i = 0; i < nums.size(); i++){
		for(int j = i+1; j < nums.size(); j++){
			if( (nums.get(i) + nums.get(j)) == target){
				resultado.addLast(i);
				resultado.addLast(j);
				return resultado;
			}
		}
	}
	
	return ArrayList<int>();
}