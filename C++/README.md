Para ejecutar los Puntos 1, 2 y 3 utilizando una sola instrucción, copia y pega la siguiente línea completa en tu terminal de PowerShell asegurándote de estar en la carpeta raíz del proyecto:

--..Actualizar y ejecutar Punto 1---
g++ C++/Punto1.cpp -o C++/Punto1.exe -lwininet; 
./C++/Punto1.exe; 


--..Actualizar y ejecutar Punto 2---
g++ C++/Punto2.cpp -o C++/Punto2.exe -lwininet; 
./C++/Punto2.exe; 


--..Actualizar y ejecutar Punto 3---
g++ C++/Punto3.cpp -o $env:TEMP\servidor_dwi.exe -lwininet -lws2_32; 
& $env:TEMP\servidor_dwi.exe


Esta única instrucción realizará lo siguiente de forma automática: primero compilará y ejecutará el Cliente SOAP para mostrar la conversión a inglés (Punto 1); inmediatamente después, compilará y ejecutará la cadena SOAP+REST para mostrar la traducción al español (Punto 2); y finalmente, compilará el Servidor HTTP en la carpeta temporal de Windows y lo pondrá en marcha (Punto 3). Una vez que veas el mensaje del servidor iniciado en la terminal,
abre tu navegador y entra a http://localhost:8080 para ver el resultado final procesado.