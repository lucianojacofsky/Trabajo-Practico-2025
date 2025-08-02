#include <vector>

#include "lib.h"
#include "calendario.h"
#include "billetera.h"
#include "blockchain.h"

using namespace std;

Billetera::Billetera(const id_billetera id, Blockchain* blockchain):
  _id(id), _blockchain(blockchain), _saldo(0)
{
}
// COMPLEJIDAD TOTAL DEL MÉTODO: O(1)
//   - Inicialización de miembros: O(1) para tipos básicos y punteros.
//   - Constructor de Billetera: O(1)
id_billetera Billetera::id() const {
  return _id;// O(1)
}
// COMPLEJIDAD TOTAL DEL MÉTODO: O(1)
//   - Retorno de un tipo básico: O(1)


void Billetera::notificar_transaccion(Transaccion t) {

  if(t.monto < 0) return; // O(1)

  if(t.origen == _id) // O(1)
  {
    _saldo -= t.monto; // O(1)

    _historial_trans.push_back(t); // O(1) amortizado 

    _envios_a_dest[t.destino]++; // O(log C)


    // Remover el antiguo destino de _dest_ordenados si ya existía.
    // Esto es crucial para reinsertarlo en la posición correcta con su nueva frecuencia.
    // El 'for' para borrar es O(C) en el peor caso.
    for(auto it = _dest_ordenados.begin(); it != _dest_ordenados.end(); it++)
    {
      if(*it == t.destino) // O(1)
      {
        _dest_ordenados.erase(it); // O(1) (para list dado un iterador)
        break; // O(1)
      }
    }
    
    // Reinsertar el destino en la posición correcta en _dest_ordenados.
    // Mantiene el orden descendente por frecuencia.
    // El 'while' para encontrar la posición es O(C) en el peor caso.
    auto it2 = _dest_ordenados.begin(); // O(1)
    
    while(it2 != _dest_ordenados.end() && _envios_a_dest[*it2] >= _envios_a_dest[t.destino]) {
        ++it2; // O(1)
    }
    _dest_ordenados.insert(it2, t.destino); // O(1) (para list dado un iterador)

  }
  else if (t.destino == _id) // O(1)
  {
    _saldo += t.monto; // O(1)

    _historial_trans.push_back(t); // O(1) amortizado 
  }

  timestamp dia = Calendario::principio_del_dia(t._timestamp); // O(1)

  
  _saldo_por_dia[dia] = _saldo; // O(log D) 
  
  return; // O(1)
}
// COMPLEJIDAD TOTAL DE "notificar_transacción": O(C + log D)
//   - Suma de operaciones:
//     - O(1) por validaciones y operaciones aritméticas.
//     - O(1) amortizado por `push_back` en vector.
//     - O(log C) por `_envios_a_dest` (acceso a map).
//     - O(C) por los bucles que manejan `_dest_ordenados` (buscar y borrar en list, buscar posición en list).
//     - O(1) por insert en list.
//     - O(log D) por `_saldo_por_dia` (acceso a map).


monto Billetera::saldo() const {
  return _saldo;// O(1)
}
// COMPLEJIDAD TOTAL DEL MÉTODO: O(1)
//   - Retorno de un tipo básico: O(1)


monto Billetera::saldo_al_fin_del_dia(timestamp t) const {

  
  timestamp principioDiaConsulta = Calendario::principio_del_dia(t); // O(1)

  auto it = _saldo_por_dia.upper_bound(principioDiaConsulta); // O(log D)

 
  if(it == _saldo_por_dia.begin()) { // O(1)
      return 100; // O(1)
  }

  
  --it; // O(1)

  return it->second; // O(1)
}
// COMPLEJIDAD TOTAL DEL MÉTODO: O(log D)
// - O(1) operaciones constantes + O(log D) de `upper_bound`.

vector<Transaccion> Billetera::ultimas_transacciones(int k) const {

  vector<Transaccion> ultimasK; // O(1)

  int TransTotal = _historial_trans.size(); // O(1)

  if(k > TransTotal) k = TransTotal; // O(1)

// Complejidad total del ciclo: O(k)
//   - O(k) iteraciones (máximo k, o TransTotal si k es mayor).
//   - O(1) operaciones en cada iteración (acceso a vector por índice y push_back).

  for(int i = 0; i < k; i++)
  {
    // Accede a las transacciones desde el final del vector para obtener las últimas.
    ultimasK.push_back(_historial_trans[TransTotal - 1 - i]); // O(1)
  }

  return ultimasK; // O(1)
}
// COMPLEJIDAD TOTAL DEL MÉTODO: O(k)
//   - 3 operaciones O(1) + O(k) operaciones en el ciclo.


vector<id_billetera> Billetera::detinatarios_mas_frecuentes(int k) const {

  vector<id_billetera> res; // O(1)

  // Asegura que no se pidan más elementos de los que hay disponibles en la lista.
  if(_dest_ordenados.size() < k) {
      k = _dest_ordenados.size(); // O(1)
  }

  auto it = _dest_ordenados.begin(); // O(1)

// Complejidad total del ciclo: O(k)
//   - O(k) iteraciones (máximo k, o size de _dest_ordenados si k es mayor).
//   - O(1) operaciones en cada iteración (acceso a elemento de list y push_back).

  for(int i = 0 ; i < k; i++)
  {
    res.push_back(*it); //O(1)
    ++it; 
  }

  return res; //O(1)
}

// COMPLEJIDAD TOTAL DEL MÉTODO: O(k)
//   - 3 operaciones O(1) + O(k) operaciones en el ciclo.