#include "Config.h"
#include "Medicion.h"
#include "MaquinaUCI.h"
#include "SalaUCI.h"
#include "fstream"
//#include <cstddef>
#include <iostream>
//#include <iterator>


using namespace std;
int cont_anomalias=0;
int estaEnRango(double val, Configuracion *conf, char Tipo)
{  

    for (int j = 0; j < 5; j++) 
    {
        if (conf[j].tipoSensor == Tipo)
        {
            if (val < conf[j].min || val > conf[j].max)
            {
                return j;
            }
        }
    }
    return 9;
}

/*
void imprimirConfiguracion(Configuracion*& config)
{
    for (int i = 0; i < 5; i ++)
    {
        cout <<"Tipo Sensor: " << config[i].tipoSensor << "\n";
        cout <<"Minimo " << config[i].min << "\n";
    }
}
*/

void imprimirConfiguracion(Configuracion*& config)
{
    Configuracion* p = config;

    while(p->tipoSensor != '0')
    {
        cout << "Tipo de sensor: " << p -> tipoSensor << "\n";
        cout << "Mínimo: " << p -> min << "\n";
        ++p;
    }

}



//Función para detectar anomalía. 

bool deteccionAnomala(const char *idPac, SalaUCI sal, Configuracion*& conf)
{
    int temp;
    
    cont_anomalias=0;
    int numeroMaquinas = sal.numMaquinas -'0';
    for(int i = 0; i < numeroMaquinas; i ++)
    {
              
        for (int r = 0; r < sal.maquinas[i].numMediciones; r++)
        {
            int k = compararChar(idPac, sal.maquinas[i].mediciones->idPaciente, 11);
            if(k == 1)  //Validación para saber si la ID es correcta. 
            {   
                for(int a = 0; a < sal.maquinas[i].mediciones[r].numLecturas; a++)
                {                    
                    if(sal.maquinas[i].mediciones[r].lecturas[a].tipoSensor != 'E')
                    {
                        double tempVal = sal.maquinas[i].mediciones[r].lecturas[a].valor; 
                        char tempTipo = sal.maquinas[i].mediciones[r].lecturas[a].tipoSensor;
                        
                        temp = estaEnRango(tempVal, conf,tempTipo);
                        
                        if(temp != 9)
                        {   cont_anomalias++;
                            cout << "--------------------------------------------------\n";
                            cout << "El paciente con id: " << sal.maquinas[i].mediciones[r].idPaciente << " tiene una anomalía en: " 
                            <<  sal.maquinas[i].mediciones[r].lecturas[a].tipoSensor << " con el valor de: " << sal.maquinas[i].mediciones[r].lecturas[a].valor
                            << " en el rango limite máximo de: " << conf[temp].max << " y rango minimo de: " << conf[temp].min << "\n";
                            cout << "--------------------------------------------------\n";                          
                        }
                    }
                }
            }
        }
    }

return 0;
}

void archivoDAT(const char *idPac, SalaUCI sal, Configuracion*& conf)
{
    int temp;

    ofstream pacienteDAT("pacientes_ecg_anomalos.dat", ios::out | ios::binary);
    
   
    pacienteDAT.write(idPac, 11);
    cout << "idPac:  " << idPac << "\n"; 

    int numeroMaquinas = sal.numMaquinas - '0';
    
    //pacienteDAT.write(reinterpret_cast<char*>(&sal.numMaquinas), sizeof(sal.numMaquinas));
    //cout << "Numero de Maquinas: " << sal.numMaquinas << "\n";
    for(int i = 0; i < numeroMaquinas; i ++)
    {
        //pacienteDAT.write(reinterpret_cast<char*>(&sal.maquinas[i].idMaquina), sizeof(sal.maquinas[i].idMaquina));
        cout << "Id de la Maquina: " << sal.maquinas[i].idMaquina << "\n";

        //if(sal.maquinas[i].numMediciones <= 0) continue;
        pacienteDAT.write(reinterpret_cast<char*>(&cont_anomalias), sizeof(sal.maquinas[i].numMediciones));
        cout <<"Numero de Anomalias: " << cont_anomalias << "\n";

        for (int r = 0; r < sal.maquinas[i].numMediciones; r++)
        {


            int k = compararChar(idPac, sal.maquinas[i].mediciones->idPaciente, 11);
            if(k == 1)  //Validación para saber si la ID es correcta. 
            {   
                
                for(int a = 0; a < sal.maquinas[i].mediciones[r].numLecturas; a++)
                {                    
                    if(sal.maquinas[i].mediciones[r].lecturas[a].tipoSensor != 'E')
                    {


                        double tempVal = sal.maquinas[i].mediciones[r].lecturas[a].valor; 
                        char tempTipo = sal.maquinas[i].mediciones[r].lecturas[a].tipoSensor;



                        temp = estaEnRango(tempVal, conf,tempTipo);
                        
                        if(temp != 9)
                        {
                            pacienteDAT.write(reinterpret_cast<char*>(&sal.maquinas->mediciones->fechaHora), sizeof(sal.maquinas->mediciones->fechaHora));                            
                            pacienteDAT.write(reinterpret_cast<char*>(&sal.maquinas->mediciones->lecturas->valor), sizeof(sal.maquinas->mediciones->lecturas->valor));
                            //pacienteDAT.write(reinterpret_cast<char*>(&sal.maquinas->mediciones->lecturas->tipoSensor), sizeof(sal.maquinas->mediciones->lecturas->tipoSensor));



                            cout << "--------------------------------------------------\n";
                            cout << "El paciente con id: " << sal.maquinas[i].mediciones[r].idPaciente << " con el valor de: " << sal.maquinas[i].mediciones[r].lecturas[a].valor
                            << " en el rango limite máximo de: " << conf[temp].max << " y rango minimo de: " << conf[temp].min << "\n"
                            << "Fecha y hora: " << sal.maquinas[i].mediciones[r].fechaHora <<"\n";
                            cout << "--------------------------------------------------\n";

                        }
                    }
                }
            }
        }
    }
pacienteDAT.close();

}
