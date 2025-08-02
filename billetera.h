#ifndef BILLETERA_H
#define BILLETERA_H

#include <string>
#include <vector>
#include "lib.h"
#include "blockchain.h"

using namespace std;

class Billetera {
  public:
    /**
     * Constructor. No se utiliza directamente, si no que se asume que será
     * llamado por la blockchain al utilizar el método `abrir_billetera`.
     */
    Billetera(const id_billetera id, Blockchain* blockchain);

    /**
     *  Retorna el id de la billetera, asignado al momento de su creación.
     */
    id_billetera id() const;

    /**
     * Método utilizado para notificar a la billetera cuando se impacta en la
     * blockchain una transacción que la implica (ya sea como origen o destino).
     *
     * Este método también es notificado al registrarse la transacción semilla.
     *
     * Complejidad esperada: O(D*log(D) + C), donde:
     *   - D es la máxima cantidad de días que una billetera estuvo activa
     *   - C es la máxima cantidad de destinatarios totales a los que una billetera envió dinero
     */
    void notificar_transaccion(Transaccion t);

    /**
     * Devuelve el saldo actual de la billetera.
     *
     * Complejidad esperada: O(1)
     */
    monto saldo() const;

    /**
     * Devuelve el saldo que tenía la billetera hacia fin del día de `t`.
     *
     * Por ejemplo, si t es el 10 de enero a las 15hs, devolveremos el saldo que
     * tenía la billetera al fin del 10 de enero.
     *
     * Se asume como precondición que t es mayor o igual al momento de la
     * creación de la billetera.
     *
     * Complejidad esperada: O(log(D)), donde D es la máxima cantidad de días
     * que una billetera estuvo activa
     */
    monto saldo_al_fin_del_dia(timestamp t) const;

    /**
     * Devuelve las últimas `k` transaccionesen las que esta billetera participó
     * (ya sea como origen o destino). Incluye la transacción semilla.
     *
     * Complejidad esperada: O(k)
     */
    vector<Transaccion> ultimas_transacciones(int k) const;

    /**
     * Devuelve los ids de las `k` billeteras a las que más transacciones le
     * realizó esta billetera.
     *
     * Complejidad esperada: O(k)
     */
    vector<id_billetera> detinatarios_mas_frecuentes(int k) const;

  private:
    /** El id de la billetera */
    const id_billetera _id;

    /** Puntero a la blockchain asociada */
    Blockchain* const _blockchain;

    /* YOO */
    monto _saldo;
    map<timestamp, monto> _saldo_por_dia;
    vector<Transaccion> _historial_trans;

    map<id_billetera, int> _envios_a_dest; // Cantidad de Dest que mando
    list<id_billetera> _dest_ordenados; // Ordeno de mayor a menor todos los dest aca
    
};

#endif

 // INVARIANTE DE REPRESENTACIÓN DE LA CLASE BILLETERA
    /*
      _saldo debe reflejar el saldo actual de la billetera,
      calculado como la suma acumulada de los montos de todas las transacciones
      en `_historial_trans` donde la billetera es destino, menos los montos
      donde la billetera es origen.
     
      _saldo_por_dia debe contener, para cada día en que la billetera tuvo al menos una transacción, una entrada cuya clave sea el timestamp del principio de ese día.
      El valor monto asociado a cada timestamp en _saldo_por_dia debe representar el saldo acumulado de la billetera al finalizar todas las transacciones de ese día, o, más precisamente, el saldo de la billetera inmediatamente después de la última transacción ocurrida en ese día.
      Las claves timestamp deben estar en estricto orden creciente.
      
      _historial_trans debe contener exclusivamente las transacciones
      de la `Blockchain` asociada en las que esta billetera ha participado
      (ya sea como origen o como destino). Además, estas transacciones deben
      mantener el orden cronológico en el que fueron registradas en la blockchain.
     
      _envios_a_dest debe almacenar, para cada id_billetera al que esta billetera ha enviado dinero, el número exacto de transacciones salientes
      realizadas a ese id_billetera específico.
      Cada id_billetera presente como clave en este mapa debe tener un valor asociado (el contador de transacciones) estrictamente mayor que cero.
     
      _dest_ordenados es una lista de IDs de billetera. Debe
      contener exactamente los mismos IDs que las claves en `_envios_a_dest`.
      Además, esta lista debe estar ordenada de forma descendente según
      la cantidad de transacciones enviadas a cada destino, tal como se
      registra en `_envios_a_dest`.
     */