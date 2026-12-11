/*int buscarMaximo(int arr[], int index). Retornar el valor máximo presente en el arreglo a
partir del índice indicado. Si el índice es incorrecto, se debe retornar el int Mínimo*/

/* EXPLICACIÓN RELEVANTE PARA ESTE EJERCICIO
Los parámetros de las funciones se pasan por valor, es decir se hace una copia de esa variable.
Si tuviera un arreglo de 10.000 elementos, se copiarian esos 10.000 cada vez que se llama a la función, esto
es algo fatal para las funciones recursivas.

Los creadores de C/C++ tomaron la siguiente desición: Únicamente se pasa por valor la dirección de memoria 
del primer elemento del array. Y con eso podemos acceder a los demás elementos, pero no podemos saber su tamaño.
Este problema se puede resolver facilmente sin la firma modificada en Java.

Por eso, para este ejercicio, añadire como tamaño también el tamaño del arreglo
- int buscarMaximo(int arr[], int index, int n)
*/

#include<iostream>
#include<climits>  //Con esto puedo obtener el INT Mínimo

using namespace std;

int buscarMaximo(int [], int, int);

int main(){

	/* LIMITACIONES DEL ARRAY EN C++
	Array es un tipo de dato crudo, no es objeto, no tiene métodos, por lo tanto no existe el arr.size() o
	algo parecido, para obtener el tamaño de un arreglo debemos hacer la siguiente operación:
	int size = tamañoTotalArray / tamañoTipoDeDato
	*/	
	int arr[] = {12, 45, 7, 89, 23};
	int size = sizeof(arr) / sizeof(arr[0]);
	
	cout << "Maximo desde indice 0: " << buscarMaximo(arr, 0, size) << '\n';  // 89
    cout << "Maximo desde indice 3: " << buscarMaximo(arr, 3, size) << '\n';  // 89
    cout << "Maximo desde indice 4: " << buscarMaximo(arr, 4, size) << '\n';  // 23
    cout << "Indice negativo (-1):  " << buscarMaximo(arr, -1, size) << '\n'; // -2147483648
    cout << "Indice fuera (5):      " << buscarMaximo(arr, 5, size) << '\n';  // -2147483648
    cout << "Arreglo vacio (n = 0): " << buscarMaximo(arr, 0, 0) << '\n';  // -2147483648
	
	
	return 0;
}


int buscarMaximo(int arr[], int index, int size){
	// 1) Validaciones iniciales
	if(arr == nullptr || size <= 0 || index < 0 || index >= size){
		return INT_MIN;
	}
	
	// 2) Caso base: llegamos hasta el último elemento válido
	if(index >= size-1){
		return arr[index];
	}
	
	// 3) Paso recursivo: obtenemos el máximo del resto del arreglo
	int maxResto = buscarMaximo(arr, index+1, size);
	
	// 4) Al llegar al final, comparamos y devolvemos el mayor
	if(arr[index] > maxResto){
		return arr[index];
	} else{
		return maxResto;
	}
}