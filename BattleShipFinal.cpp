#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

//Variable para el tamaño del arreglo.
const int SIZE = 11; 
//Variable constate para los colores. 
const string RED        = "\x1B[31m",
             GREEN      = "\x1B[32m",
             YELLOW     = "\x1B[33m",
             BLUE       = "\x1B[34m",
             MAGENTA    = "\x1B[35m",
             CYAN       = "\x1B[36m",
             LIGHT_BLUE = "\x1B[96m",
             RESET      = "\033[0m";

// Prototipo de cada función.
void menu();
void instructions();
void matrixCreator(char table[][SIZE]);
void clear_screen() { cout << "\033[2J\033[H"; }
void printMatrix(char table[][SIZE]);
bool isValidPlacement(char table[][SIZE], int rowIndex, int colIndex, int shipSize, char orientation);
void inputShips(char table[][SIZE]);
void inputArt();
bool hasShipsLeft(char shipGrid[][SIZE]);
void takeTurn(int playerNum, char myShips[][SIZE], char myShots[][SIZE], char enemyShips[][SIZE]);
void battlePhase(char p1Ships[][SIZE], char p1Shots[][SIZE], char p2Ships[][SIZE], char p2Shots[][SIZE]);
void certifcate ();

//Función main
int main(){
    //Variable para la decisión del usuario.
    int choice = 0;
    //Ciclo de inicialización del juego, si es 3 el juego se detiene.
    while (choice != 3) {
        //Función menu que despligas instrucciones para comenzar.
        menu();
        //Validación del cin que ignora mil caracteres hasta que se presione Enter ('/n').
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            choice = 0;
            continue;
        }
        //Estructura de decisión si el usuario escoge 1 comienza el juego.
        if (choice == 1) {

            //Declaración de arreglos.
            //Arreglo Player 1.
            char p1Ships[SIZE][SIZE], p1Shots[SIZE][SIZE];
            //Arreglo Player 2.
            char p2Ships[SIZE][SIZE], p2Shots[SIZE][SIZE];

            //Funciones para inicializar cada uno de los arreglos.
            matrixCreator(p1Ships);
            matrixCreator(p1Shots);
            matrixCreator(p2Ships);
            matrixCreator(p2Shots);

            //Clear screen para resaltar la elección de barcos.
            clear_screen();

            //Output para señalar el turno del Player 1 a seleccionar la posición de sus barcos.
            cout << CYAN << "======= PLAYER 1: PLACE YOUR SHIPS =======" << RESET << endl;
            
            //Función con el arreglo del Player 1 como parametro para que escoja la posción de sus barcos.
            inputShips(p1Ships);

            //Output para confirmar que se completó la selección.
            cout << "Player 1 placement complete! Press Enter to pass to Player 2...";
            //Cin que ignora mil caracteres hasta que se presione Enter ('/n').
            cin.ignore(1000, '\n');
            cin.get();

            //Clear screen para resaltar la selección del Player 2.
            clear_screen();
            ///Output para señalar el turno del Player 1 a seleccionar la posición de sus barcos.
            cout << MAGENTA << "======= PLAYER 2: PLACE YOUR SHIPS =======" << RESET << endl;

            // Función con el arreglo del Player 2 como parametro para que escoja la posción de sus barcos.
            inputShips(p2Ships);

            //Output para confirmar que se completó la selección.
            cout << "Player 2 placement complete! Press Enter to start the battle...";
            //Cin que ignora mil caracteres hasta que se presione Enter ('/n').
            cin.ignore(1000, '\n');
            cin.get();

            //Función que inicia la batalla entre Player 1 y Player 2.
            //Recibe 4 arreglos argumentos: cada jugador tiene un arreglo para registrar las jugadas que hace contra su oponente (p1Shots y p2shots)
            // y dos arreglos que tienen la posición de sus barcos (p1Ships y p2Ships).
            battlePhase(p1Ships, p1Shots, p2Ships, p2Shots);
        } 

        //Estructura de decisión: si usuario escoge 2 el programa muestra las instrucciones del juego.
        else if (choice == 2) {
            //Función que contiene las intrucciones del juego por si el usuario desea consultarlas antes de iniciar.
            instructions();
        } 
        //Si el usuario escoge 3 se detiene el loop y sale del programa.
        else if (choice == 3) {
            return 0;
        } 

        //Validación de input si el usuario ingresa cualquier valor que no sea 1, 2 o 3.
        else {
            //Output para notificar el error al usuario.
            cout << RED << "Invalid option. Try again." << RESET << endl;
        }
    }

    return 0;
}


//Función void para desplegar las opciones del menú.
void menu(){
    clear_screen();

    //Output con el logo del juego.
    cout<<"\n"<<endl;
    cout << R"ART(██████╗  █████╗ ████████╗████████╗██╗     ███████╗
██╔══██╗██╔══██╗╚══██╔══╝╚══██╔══╝██║     ██╔════╝
██████╔╝███████║   ██║      ██║   ██║     █████╗
██╔══██╗██╔══██║   ██║      ██║   ██║     ██╔══╝
██████╔╝██║  ██║   ██║      ██║   ███████╗███████╗
╚═════╝ ╚═╝  ╚═╝   ╚═╝      ╚═╝   ╚══════╝╚══════╝)ART" << RED <<   R"ART(
███████╗██╗  ██╗██╗██████╗
██╔════╝██║  ██║██║██╔══██╗
███████╗███████║██║██████╔╝
╚════██║██╔══██║██║██╔═══╝
███████║██║  ██║██║██║
╚══════╝╚═╝  ╚═╝╚═╝╚═╝)ART" << RESET << endl;
    cout << "======================================================" << endl;  

    //Output con las opciones del menú.
    cout << "1. START GAME" << "\n2. INSTRUCTIONS" << "\n3. EXIT" << endl;
    cout << "ENTER THE NUMBER FOR THE OPTIONS THAT YOU WANT: ";
}

//Función void que despliega las instrucciones del juego.
void instructions(){
    //Función clear screen para resaltar las instrucciones.
    clear_screen();

    //Ouput del logo de instrucciones.
    cout<<"\n"<<endl;
    cout << R"ART(██╗███╗   ██╗███████╗████████╗██████╗ ██╗   ██╗ ██████╗████████╗██╗ ██████╗ ███╗   ██╗███████╗
██║████╗  ██║██╔════╝╚══██╔══╝██╔══██╗██║   ██║██╔════╝╚══██╔══╝██║██╔═══██╗████╗  ██║██╔════╝
██║██╔██╗ ██║███████╗   ██║   ██████╔╝██║   ██║██║        ██║   ██║██║   ██║██╔██╗ ██║███████╗
██║██║╚██╗██║╚════██║   ██║   ██╔══██╗██║   ██║██║        ██║   ██║██║   ██║██║╚██╗██║╚════██║
██║██║ ╚████║███████║   ██║   ██║  ██║╚██████╔╝╚██████╗   ██║   ██║╚██████╔╝██║ ╚████║███████║
╚═╝╚═╝  ╚═══╝╚══════╝   ╚═╝   ╚═╝  ╚═╝ ╚═════╝  ╚═════╝   ╚═╝   ╚═╝ ╚═════╝ ╚═╝  ╚═══╝╚══════╝)ART" << endl <<
                "==============================================================================================\n" << endl;
    //Ouputs con las instrucciones del juego.
    cout << "- Each player places 5 ships on a 10x10 grid (Rows A-J, Columns 0-9)." << endl;
    cout << "- Ships: one size 2, two size 3, one size 4, and one size 5." << endl;
    cout << "- Orientation 'H' places the ship to the RIGHT from your coordinate." << endl;
    cout << "- Orientation 'V' places the ship DOWNWARDS from your coordinate." << endl;
    cout << "- The fisrt player to sink all their opponents's ships WINS." << endl;
    cout << "- Symbols: " << BLUE << "~" << RESET << " = Water, "
         << GREEN << "*" << RESET << " = Ship, "
         << RED << "X" << RESET << " = Hit, "
         << YELLOW << "O" << RESET << " = Miss." << endl;

    //Output para redirigir al usuario al menú.
    cout << "\nPress Enter to return to menu...";
    //Cin que ignora mil caracteres hasta que se presione Enter ('/n').
    cin.ignore(1000, '\n');
    cin.get();
}

//Función void que desplega en pantalla el arreglo en forma de matríz.
void matrixCreator(char table[][SIZE]){

    //Variables tipo char para crear los 'headers' del tablero.
    //Las columnas están identificadas con números.
    char headerColum = '0';
    //Las filas está identificadas con letras.
    char headerRow = 'A';
    //Inicializar el elemento [0][0] con un espacio para mejorar la visualización del tablero.
    table[0][0] = ' ';

    //Ciclo para identificar cada columnaa con un número.
    for (int col = 1; col < SIZE; col++) {
        table[0][col] = headerColum;
        headerColum++;
    }

    //Ciclo para identificar cada fila con una letra.
    for (int row = 1; row < SIZE; row++) {
        table[row][0] = headerRow;
        headerRow++;

        //Ciclo para que el resto del tablero tenga '~' simulando el mar dónde está cada barco.
        for (int col = 1; col < SIZE; col++) { 
            table[row][col] = '~';
        }
    }
}

//Función void que despliga en la pantalla los arreglos y asigna colores a cada char.
void printMatrix(char table[][SIZE]){ 
    
    //Ciclo anidado que itera por todo el arreglo.
    for( int row = 0 ; row < SIZE; row++){
        for(int col = 0; col < SIZE; col++){

            //Estructura de decisión para asignar colores según el char correspondiente.
            //Todos los output tienen setw para mejor visualización.

            //Si es '~' azul para representar el mar.
            if(table[row][col] == '~')
                cout << LIGHT_BLUE << setw(3) << table[row][col] << RESET;
            
            //Si es '*' verde para representar a los barcos.
            else if(table[row][col] == '*')
                cout << GREEN << setw(3) << table[row][col] << RESET;

            //Si es 'X' rojo para representar que un barco fue impactado.
            else if(table[row][col] == 'X')
                cout << RED << setw(3) << table[row][col] << RESET;
            
            //Si es 'O' amarillo para representar que el intento fue fallido.
            else if(table[row][col] == 'O')
                cout << YELLOW << setw(3) << table[row][col] << RESET;

            else 
            cout << setw(3) << table[row][col];
        }
        cout << endl;
    }
    cout << endl;
}

//Función que desplega header en la pantalla cuando el usuario va ingresar la posción de los barcos ('*')
void inputArt(){

    cout<<"\n"<<endl;
    cout<< R"ART(██████╗ ██╗      █████╗  ██████╗███████╗
██╔══██╗██║     ██╔══██╗██╔════╝██╔════╝
██████╔╝██║     ███████║██║     █████╗
██╔═══╝ ██║     ██╔══██║██║     ██╔══╝
██║     ███████╗██║  ██║╚██████╗███████╗
╚═╝     ╚══════╝╚═╝  ╚═╝ ╚═════╝╚══════╝)ART" << endl;
    cout << RED << R"ART(███████╗██╗  ██╗██╗██████╗
██╔════╝██║  ██║██║██╔══██╗
███████╗███████║██║██████╔╝
╚════██║██╔══██║██║██╔═══╝
███████║██║  ██║██║██║
╚══════╝╚═╝  ╚═╝╚═╝╚═╝)ART" << RESET << endl;
    cout << "=============================================" << endl;
}

//Función void para que cada usuario ingrese la posición de sus barcos('*').
void inputShips(char table[][SIZE]) {
    char orientation, row;
    int col, shipSize = 2, ships_quantity = 1;
   
    //Ciclo que itere cinco veces para la posición de cada barco('*').
    for (int ships = 0; ships < 4; ships++) {

        //Estructura de decisión si el tamaño del barco('*') es 3, la cantidad de barcos son dos.
        if (shipSize == 3)
            //Asignar a la variable de cantidad de barcos a dos.
            ships_quantity = 2;
        else
            //La cantidad del resto de los barcos es 1.
            ships_quantity = 1;

        //Ciclo para iterar por la cantidad de cada barco según su tamaño (son dos barcos de tamaño 3).
        for (int i = 0; i < ships_quantity; i++) {

            //Variable booleana como flag para detener el ciclo.
            bool placed = false;

            //Ciclo para iterar mientras cada uno de los barcos es ubicado en su pocisión. 
            while (!placed) {

                clear_screen();

                //Función que despliega en pantalla el logo de esta sección.
                inputArt();

                //Función que despliega el arreglo en forma de matríz para represntar el tablero.
                printMatrix(table);

                //Output para dar instrucciones al usuario de escoger la posición horizontal o vertical.
                //Incluye variablo shipSize que indica el tamaño del barco ('*').
                cout << "\nEnter the orientation for your size " << shipSize<< " ship ('H' for horizontal, 'V' for vertical): ";
                //Guardar en la variable orientation la respuesta del usuario.
                cin >> orientation;
                
                //Estructura de decisión para convertir letras minúculas a mayúsculas en caso de que el usuario no las ingrese mayúsculas.
                if (orientation >= 'a' && orientation <= 'z') {
                    orientation -= 32;
                }

                //Estrutura de decisión si la posición es horizontal o vertical.
                if (orientation == 'H') {
                    //Si es horizontal primero pide al usuario la fila donde se posicionará el barco('*')
                    cout << "Which ROW (A-J) do you want to place your ship: ";
                    //Guarda la fila en la variable row.
                    cin >> row;
                    //Luego pide al usuario la columna en la que se ubicará de deracha a izquierda.
                    cout << "Enter the COLUMN (0-9) for the stern (extends from that point to the right): ";
                    //Ciclo que itera hasta que se guarde el valor ingresado en la variable col.
                    while (!(cin >> col)) {
                        cin.clear();
                        //Validación de que el valor ingresado está dentro del rango de columnas.
                        cin.ignore(1000, '\n');
                        cout << RED << "Enter a valid number (0-9): " << RESET;
                    }
                } 
                
                else if (orientation == 'V') {
                    ////Si es vertical primero pide al usuario la columna donde se posicionará el barco('*')
                    cout << "Which COLUMN (0-9) do you want to place your ship: ";
                    //Ciclo que itera hasta que se guarde el valor ingresado en la variable col.
                    while (!(cin >> col)) {
                        cin.clear();
                        //Validación de que el valor ingresado está dentro del rango de columnas.
                        cin.ignore(1000, '\n');
                        cout << RED << "Enter a valid number (0-9): " << RESET;
                    }
                    //Luego pide al usuario la fila en la que se ubicará de arriba hacia abajo.
                    cout << "Enter the ROW (A-J) for the stern (extends from that point to downwards): ";
                    //Guarda la fila en la variable row.
                    cin >> row;
                } 
                
                //Si el usuario ingresa cualquier letra que no sea H o V informa al usuario que no es válido.
                else {
                    cout << RED << "Invalid orientation! Press Enter to try again..." << RESET;
                    //Cin para recoger el Enter.
                    cin.ignore(1000, '\n');
                    cin.get();
                    continue;
                }
                //Estructura de decisión para convertir a mayúscula cualquiera de las letra ingresada por usuario al 
                //seleccionar la fila.
                if (row >= 'a' && row <= 'z') {
                    row -= 32;
                }
                
                //Variables para generar los índices de cada elemento del arreglo según los valores que el usuario ingrese.
                int rowIndex = row - 64;
                int colIndex = col + 1;
                
                //Estructura de decisión para validar que las posiciones que usuario ingrese no revancen el límite del tablero.
                //Invocación de isValidPlacement para hacer este cálculo.
                if (isValidPlacement(table, rowIndex, colIndex, shipSize, orientation)) {

                    //Ciclo de que itera por el tamaño del barco para ubicar su posición.
                    for (int i = 0; i < shipSize; i++) {
                        
                        //Estrutura de decisión para úbicar a los barcos('*').
                        if (orientation == 'H') {\
                            //Si es horizontal itera por las columnas a la derecha.
                            table[rowIndex][colIndex + i] = '*';
                        } else {
                            //Si es vertical itera por las filas hacia abajo.
                            table[rowIndex + i][colIndex] = '*';
                        }
                    }
                    //Si la validación de la posición de cada barco es correcta y luego de colocar todo 
                    placed = true;
            
                } 
                //Notificación al usuario de que la posición en la que coloca el barco('*') no es correcta.
                else {
                    cout << RED << "Invalid position! Out of bounds or overlapping. Press Enter..." << RESET;
                    cin.ignore(1000, '\n');
                    cin.get();
                }
            }
        }
        //Suma uno al shipSize para poder ubicar los barcos de diferentes tamaños.
        shipSize++;
    }
}

//Función booleana para evaluar si la posición de los barcos('*') es válida y no es mayor al tamaño del arreglo.
bool isValidPlacement(char table[][SIZE], int rowIndex, int colIndex, int shipSize, char orientation) {

    //Estruturas de decisiones para evaluar si la posición de los barcos('*') es válida.
    //Si el valor de la variable orientation no es H (horizontal) o V Vertical no es válida, devuelve falso.
    if (orientation != 'H' && orientation != 'V') 
        return false;

    //Si el valor de los indices de los elementos del arreglo son menores a 1 o mayores al tamaño del arreglo, devuelve falso.
    if (rowIndex < 1 || rowIndex >= SIZE || colIndex < 1 || colIndex >= SIZE) 
        return false;

    //En caso de ser horizontal.
    if (orientation == 'H') {
        //Si el indice de la columna sumado al tamaño del barco son mayores al tamaño del arreglo, devuelve falso. 
        if (colIndex + shipSize > SIZE) 
            return false;

        //Ciclo que itera por las columnas para identificar que no haya "overlapping" de los barcos.
        for (int i = 0; i < shipSize; i++) {
            //Si el elemento del indice no es el simbolo de mar ('~'), devuelve falso
            if (table[rowIndex][colIndex + i] != '~') 
                return false;
        }
    }
    
    //En caso de ser una posición vertical.
    else {
        //Si el indice de la fila sumado al tamaño del barco son mayores al tamaño del arreglo, devuelve falso. 
        if (rowIndex + shipSize > SIZE)
            return false;
        //Ciclo que itera por las filas para identificar que no haya "overlapping" de los barcos.
        for (int i = 0; i < shipSize; i++) {
            //Si el elemento del indice no es el simbolo de mar ('~'), devuelve falso
            if (table[rowIndex + i][colIndex] != '~') 
                return false;
        }
    }

    //Devuelve cierto si la posicón del barco no cumple con niguna de las condiciones anteriores.
    return true;
}

//Función para el turno de los jugadores.
void takeTurn(int playerNum, char myShips[][SIZE], char myShots[][SIZE], char enemyShips[][SIZE]){
    clear_screen(); 

    //Output con estructura de decisión para cambiar el color según el turno del jugador.
    //Cyan para Player 1, Magenta para player 2.
    cout << (playerNum == 1 ? CYAN : MAGENTA) << "======= PLAYER " << playerNum << "'S TURN =======" << RESET << endl;
   
    //Output con header para destar el tablero con las jugadas del jugador.
    cout << R"ART(                         _        _
_  _ ___ _  _ _ _   __| |_  ___| |_ ___
| || / _ \ || | '_| (_-< ' \/ _ \  _(_-<
\_, \___/\_,_|_|   /__/_||_\___/\__/__/
|__/)ART" << endl;
    //Función printMatrix para desplegar en pantalla el tablero con las jugadas.
    printMatrix(myShots);

    //Outpu con header para destacar en la pantalla el tablero con los barcos('*') del jugador de turno
    cout << "\n" << R"ART(                      ___ _         _
_  _ ___ _  _ _ _  | __| |___ ___| |_
| || / _ \ || | '_| | _|| / -_) -_)  _|
\_, \___/\_,_|_|   |_| |_\___\___|\__|
|__/)ART" << endl;
    //Función printMatrix para desplegar en pantalla el tablero con los barcos('*').
    printMatrix(myShips);

    //Variables char que captura las filas.
    char rowChar;
    //Variable enteras que capturan la columna y el indice de los elementos del arreglo.
    int col, rowIndex, colIndex;
    //Variable booleana para utilizar como flag y evaluar si la jugada es válida.
    bool validShot = false;

    //Ciclo que itera hasta que la variable validShot devuelva true, que la jugada sea válida.
    while (!validShot){

        //Ouput que pide al usuario la la fila y la columna que desea atacar.
        cout << "Enter target ROW (A-J) and COLUMN (0-9) (e.g., B 4): ";
        //Input del char de la fila.
        cin >> rowChar;

        //Input de la columna en ciclo para asegurar que se guarde apropiadamente.
        while (!(cin >> col)){
            cin.clear();
            //Ignora hasta 1000 inputs O si es enter
            cin.ignore(1000, '\n'); 
            cout << RED << "Enter a valid column number (0-9): " << RESET;
        }

        //Estructura de desición para convertir la letras minusculas en mayusculas en caso de que usuario las ingrese minusculas.
        if (rowChar >= 'a' && rowChar <= 'z'){
            rowChar -= 32;
        }

        //Variables para convertir en indices del arreglo los input del usuario.
        rowIndex = rowChar - 64;
        colIndex = col + 1;
       
        //Estructura de decisión que calcular si el ataque está dentro de los límites del arreglo.
        if (rowIndex < 1 || rowIndex >= SIZE || colIndex < 1 || colIndex >= SIZE){
            //Si los indices son menores a 1 y mayores al tamaño del arreglo, despliga output para notificar que está fuera del limite.
            cout << RED << "Out of bounds! Use rows A-J and columns 0-9." << RESET << endl;                
        } 
        
        //Si el elemento del indice seleccionado por el usuario no es '~', notifica que ya ha jugado en ese indice.
        else if (myShots[rowIndex][colIndex] != '~'){
            cout << YELLOW << "You already fired at " << rowChar << col << "! Choose another target." << RESET << endl;
        } 
        
        //Si ninguna de las condiciones anteriores se cumple la jugada es válida.
        else {
            validShot = true;
        }
    }

    //Esctructura de decisión para determinar si la jugada es certera, da en un barco('*'), o falla.
    if (enemyShips[rowIndex][colIndex] == '*'){
        //Si el elemento del indice indicado por el judador es certero, despliega output verde anunciado el acierto.
        cout << GREEN << "\n>>> DIRECT HIT at " << rowChar << col << "! <<<" << RESET << endl;
        //Registra en ambos arreglos, el de jugadas del atacante y el barcos del atacado, que un barco fue afectado con una 'X'.
        myShots[rowIndex][colIndex] = 'X';
        enemyShips[rowIndex][colIndex] = 'X';
    } 
    
    else {
        //Si el en el indice no hay '*'(de los barcos), despliega output para notificar el desacierto.
        cout << BLUE << "\n>>> SPLASH! Missed at " << rowChar << col << ". <<<" << RESET << endl;
        //Registra en ambos arreglos, el de jugadas del atacante y el barcos del atacado, el indice en que falló el judaor con una 'O'.
        myShots[rowIndex][colIndex] = 'O';
        enemyShips[rowIndex][colIndex] = 'O';
    }

    //Output para que el jugador termine su turno.
    cout << "Press Enter to end your turn...";
    //Input para recoge el enter.
    cin.ignore(1000, '\n');
    cin.get();
}

//Función booleana para determinar si quedan barcos('*') en los arreglos.
bool hasShipsLeft(char shipGrid[][SIZE]) {
    //Ciclo anidado que recorre el arreglo para identificar '*'.
    for (int row = 1; row < SIZE; row++) {
        for (int col = 1; col < SIZE; col++) {
            //Si identifica un barco('*') en el arreglo devuelve cierto.
            if (shipGrid[row][col] == '*') 
                return true;
        }
    }
    //Si no identifica un barco('*'), devuelve falso.
    return false;
}

//Función void que distribuye los turnos de cada jugados.
void battlePhase(char p1Ships[][SIZE], char p1Shots[][SIZE], char p2Ships[][SIZE], char p2Shots[][SIZE]){
    //Variable booleana para alternar los turnos de ambos jugadores
    bool turn = true;

    //Ciclo que itera mientras que le queden barcos('*') a cada jugador.
    while (hasShipsLeft(p1Ships) && hasShipsLeft(p2Ships)){

        //Si el valor de turn es true le corresponde jugar al Playe 1.
        if (turn) {
            //Funición takeTurn para que inicie el turno del jugador.
            //Argumentos: número del jugador, arreglo de sus barcos, arreglo de sus jugadas y el arreglo de los barcos de su oponente.
            takeTurn(1, p1Ships, p1Shots, p2Ships);
        } 
        
        //Si el valor de turn es true le corresponde jugar al Playe 2.
        else {
            //Funición takeTurn para que inicie el turno del jugador.
            //Argumentos: número del jugador, arreglo de sus barcos, arreglo de sus jugadas y el arreglo de los barcos de su oponente.
            takeTurn(2, p2Ships, p2Shots, p1Ships);
        }

        //Se le asigna el opuesto del valor de turn a la variable turn para alternar entre cada jugador.
        turn = !turn;
    }

    //Función clear screen para destacar el output del final del partido.
    clear_screen();
    //Ouput para anunciar al juagdor ganador.
    cout << GREEN << "====================================" << endl;
    //Estructura de decisión que asigna el número del jugador ganador según el turno.
    cout << "    GAME OVER! PLAYER " << (!turn ? 1 : 2) << " WINS!    " << endl;
    cout << "====================================" << RESET << endl;

    //Función para generar un certificado al ganador.
    certifcate();

    //Ouput para redirigir a los usuarios al menú principal.
    cout << "Press Enter to return to the main menu...";
    ////Input para recoge el enter.
    cin.ignore(1000, '\n');
    cin.get();
}

//Función para generar certificado al ganador.
void certifcate (){
    //Varibales tipo string para el nombre del ganador.
    string name;
    //Variables tipo string para guardar el formato del certificado.
    string certifcateTop;
    string certifcateBottom;
    //Variable tipo string para el certificado.
    string certificate;

    //Output para guardar el pedir el nombre al usuario.
    cout<<"Congratulations! Please enter your name: ";
    //Input para guardar en la variable namr el nombre del usuario.
    getline(cin, name);

    //Declaración de ofstream para generar el certificado.
    ofstream certificateBridge;

    //Inicialización del ofstream con el archivo.
    certificateBridge.open("ChampionCertificate.txt");

    //Variable con la parte superio del certificado.
    certifcateTop="  __________________________________________\n\n  Asociación Puertorriqueña de Juegos de Mesa\n   entrega a: \n\n";

    //Variable con la parte inferior del certificado.
    certifcateBottom="\n\n  Campeón nacional de Battleship.\n  Entregado en San Juan, Puerto Rico\n\n  __________________________________________\n\n";

    //Input al archivo la parte superior, el nombre del usuario y la parte inferior del archivo.
    certificateBridge<<certifcateTop<<"  "<<name<<certifcateBottom<<endl;

    //Cerar vínculo con el archivo.
    certificateBridge.close();

    //Inicialización de ifstream para leer el archivo y desplegarlo en pantalla.
    ifstream showCertificate("ChampionCertificate.txt");
    cout<<"  __________________________________________";
    cout<<"\n\n  ----------Certificado de Campeón----------"<<endl;

    //Ciclo para leer todo el archivo del certificado.
    while(getline(showCertificate,certificate)){
        
        //Output para desplegar cada linea del archivo.
        cout<<certificate<<endl;
       
    }

    //Cerrar vínculo con el archivo.
    showCertificate.close();



}
