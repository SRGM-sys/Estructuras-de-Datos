/* public List<String> getPedidosPorCliente(List<Pedido> listaPedidos, String cliente).
Implemente un método llamado getPedidosPorCliente que reciba como parámetros
la lista global con todos los pedidos registrados en la tienda y una cadena de texto que represente el
nombre del cliente a buscar. El método debe filtrar las órdenes y retornar una nueva lista unificada
(List<String>) que contenga absolutamente todos los productos solicitados por ese cliente en
particular, manteniendo el orden cronológico en el que fueron comprados.

- El ejercicio nos da la clase Pedido
*/

#include <iostream>
#include <string>
#include "../TDAs/LinkedList(S).h"

using namespace std;

class Pedido{

private:
	int numero;
	string cliente;
	LinkedList<string> productos;

public:
	// Constructor
	Pedido(int n,const string c,const LinkedList<string>& p): numero(n), cliente(c), productos(p) {}
	
	int getNumero() const{
		return numero;
	}
	
	string getCliente() const{
		return cliente;
	}
	
	const LinkedList<string>& getProductos() const{
		return productos;
	}
};

LinkedList<string> getPedidosPorCliente(const LinkedList<Pedido>&, string);

int main(){
	// Productos del pedido 1 (Ana)
	LinkedList<string> p1;
	p1.addLast("Teclado");
	p1.addLast("Mouse");
	
	// Productos del pedido 2 (Luis)
	LinkedList<string> p2;
	p2.addLast("Monitor");
	
	// Productos del pedido 3 (Ana)
	LinkedList<string> p3;
	p3.addLast("Audifonos");
	p3.addLast("Mousepad");
	
	// Lista global de pedidos
	LinkedList<Pedido> listaPedidos;
	listaPedidos.addLast(Pedido(101, "Ana", p1));
	listaPedidos.addLast(Pedido(102, "Luis", p2));
	listaPedidos.addLast(Pedido(103, "Ana", p3));
	
	// Buscar pedidos de "Ana"
	string clienteBuscado = "Ana";
	LinkedList<string> resultado = getPedidosPorCliente(listaPedidos, clienteBuscado);
	
	cout << "Productos pedidos por " << clienteBuscado << ": " << resultado << endl;
	
	// Verificar que la lista original no se vació
	cout << "Total de pedidos registrados (sin modificar): " << listaPedidos.size() << endl;
	
	return 0;
}

LinkedList<string> getPedidosPorCliente(const LinkedList<Pedido>& pedidos, string cliente){
	LinkedList<string> resultadoPedidos;
	
	// Recorre cada pedido usando el Iterator
	for(const Pedido& pedido: pedidos){
		if(pedido.getCliente() == cliente){
			for(const string& producto : pedido.getProductos()){
				resultadoPedidos.addLast(producto);
			}
		}
	}
	
	return resultadoPedidos;
}