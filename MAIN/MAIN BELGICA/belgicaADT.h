/*
query 1:

    datos de estaciones de belgica:

        - PTCAR ID: Identificador único de la estación (Entero)
        - Stopping point name: Nombre de la estación (String de hasta 27 caracteres)
        - Area: Identificador y nombre del área geográfica separados por un guión medio (String de hasta 19 caracteres). De aquí en adelante, al mencionar área, siempre se refiere al nombre y nunca al identificador.
        - Geo Point: Latitud y Longitud de la estación separados por “, ” (double)
    
    ejemplo de estructura:
        PTCAR ID;Stopping point name;Area;Geo Point

    datos de trenes de belgica:
        - DATDEP: Fecha operativa en formato ddMMMyyyy con el mes abreviado en inglés y en mayúsculas (String de 9 caracteres)
        - TRAIN_NO: Identificador del tren (String de hasta 7 caracteres)
        - TRAIN_SERV: Nombre del operador del servicio (String de hasta 10 caracteres)
        - RELATION: Nombre de la línea del servicio (String de hasta 7 caracteres)
        - PTCAR_NO: Identificador de la estación del servicio (int)
        - PLANNED_DATE_ARR: Fecha de la llegada prevista del servicio a la estación en formato ddMMMyyyy con el mes abreviado en inglés y en mayúsculas (String de 9 caracteres)
        - PLANNED_TIME_ARR: Hora de la llegada prevista del servicio a la estación en formato H:mm:ss (String de hasta 8 caracteres)
        - PLANNED_DATE_DEP: Fecha de la salida prevista del servicio desde la estación en formato ddMMMyyyy con el mes abreviado en inglés y en mayúsculas (String de 9 caracteres)
        - PLANNED_TIME_DEP: Hora de la salida prevista del servicio desde la estación en formato H:mm:ss (String de hasta 8 caracteres)
        - DELAY_ARR: Segundos de demora de la llegada del servicio a la estación (int). Si es negativo es porque llegó adelantado.
        - DELAY_DEP: Segundos de demora de la salida del servicio desde la estación (int). Si es negativo es porque salió adelantado.

    ejemplo de estructura:
        DATDEP;TRAIN_NO;TRAIN_SERV;RELATION;PTCAR_NO;PLANNED_DATE_ARR;PLANNED_TIME_ARR;PLANNED_DATE_DEP;PLANNED_TIME_DEP;DELAY_ARR;DELAY_DEP


    salida query 1:
        - salida de ejemplo: estacion;area;demora_llegada;demora_salida
*/