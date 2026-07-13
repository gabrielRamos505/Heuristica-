#include <iostream>

using namespace std;

void ingresarDatos(int &filas, int &columnas, int **&costos, int *&oferta, int *&demanda) {
    cout << "--- CONFIGURACION INICIAL ---\n";
    cout << "Ingrese la cantidad de origenes, filas: ";
    cin >> filas;
    cout << "Ingrese la cantidad de destinos, columnas: ";
    cin >> columnas;

    costos = new int *[filas];
    for (int i = 0; i < filas; i++) {
        costos[i] = new int[columnas];
    }
    oferta = new int[filas];
    demanda = new int[columnas];

    cout << "\n--- INGRESO DE MATRIZ DE COSTOS ---\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            cout << "Costo Unitario [" << i + 1 << "][" << j + 1 << "]: ";
            cin >> costos[i][j];
        }
    }

    cout << "\n--- INGRESO DE OFERTA ---\n";
    for (int i = 0; i < filas; i++) {
        cout << "Oferta Origen " << i + 1 << ": ";
        cin >> oferta[i];
    }

    cout << "\n--- INGRESO DE DEMANDA ---\n";
    for (int j = 0; j < columnas; j++) {
        cout << "Demanda Destino " << j + 1 << ": ";
        cin >> demanda[j];
    }
}

int obtenerSegundoMinimo(int *arreglo, bool *activos, int tamano) {
    int min1 = 1000000, min2 = 1000000;
    int contador_activos = 0;

    for (int i = 0; i < tamano; i++) {
        if (activos[i]) {
            contador_activos++;
            if (arreglo[i] <= min1) {
                min2 = min1;
                min1 = arreglo[i];
            } else if (arreglo[i] < min2) {
                min2 = arreglo[i];
            }
        }
    }
    return contador_activos > 1 ? min2 : min1;
}

void ejecutarHPDC(int filas, int columnas, int **costos, int *oferta, int *demanda, int **asignacion) {
    bool *fila_activa = new bool[filas];
    bool *col_activa = new bool[columnas];

    for (int i = 0; i < filas; i++) fila_activa[i] = true;
    for (int j = 0; j < columnas; j++) col_activa[j] = true;

    int filas_pendientes = filas;
    int cols_pendientes = columnas;

    while (filas_pendientes > 0 && cols_pendientes > 0) {
        int mejor_fila = -1, mejor_col = -1;
        int max_score = -1000000;
        int min_costo_desempate = 1000000;

        for (int i = 0; i < filas; i++) {
            if (!fila_activa[i]) continue;

            int *temp_fila = new int[columnas];
            for (int c = 0; c < columnas; c++) temp_fila[c] = costos[i][c];
            int alt_f = obtenerSegundoMinimo(temp_fila, col_activa, columnas);
            delete[] temp_fila;

            for (int j = 0; j < columnas; j++) {
                if (!col_activa[j]) continue;

                int c_actual = costos[i][j];

                int *temp_col = new int[filas];
                for (int r = 0; r < filas; r++) temp_col[r] = costos[r][j];
                int alt_c = obtenerSegundoMinimo(temp_col, fila_activa, filas);
                delete[] temp_col;

                int score = alt_f - c_actual + alt_c - c_actual;

                if (score > max_score || (score == max_score && c_actual < min_costo_desempate)) {
                    max_score = score;
                    mejor_fila = i;
                    mejor_col = j;
                    min_costo_desempate = c_actual;
                }
            }
        }

        if (mejor_fila == -1) break;

        int volumen = oferta[mejor_fila] < demanda[mejor_col] ? oferta[mejor_fila] : demanda[mejor_col];
        asignacion[mejor_fila][mejor_col] = volumen;

        oferta[mejor_fila] -= volumen;
        demanda[mejor_col] -= volumen;

        if (oferta[mejor_fila] == 0) {
            fila_activa[mejor_fila] = false;
            filas_pendientes--;
        } else if (demanda[mejor_col] == 0) {
            col_activa[mejor_col] = false;
            cols_pendientes--;
        }
    }

    delete[] fila_activa;
    delete[] col_activa;
}

void mostrarResultados(int filas, int columnas, int **asignacion) {
    cout << "\n============================================\n";
    cout << "MATRIZ DE ASIGNACION\n";
    cout << "============================================\n";
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < columnas; j++) {
            cout << asignacion[i][j] << "\t";
        }
        cout << "\n";
    }
}

void liberarMemoria(int filas, int **costos, int *oferta, int *demanda, int **asignacion) {
    for (int i = 0; i < filas; i++) {
        delete[] costos[i];
        delete[] asignacion[i];
    }
    delete[] costos;
    delete[] asignacion;
    delete[] oferta;
    delete[] demanda;
}

int main() {
    int filas = 0, columnas = 0;
    int **costos = NULL;
    int *oferta = NULL;
    int *demanda = NULL;

    ingresarDatos(filas, columnas, costos, oferta, demanda);

    int **asignacion = new int *[filas];
    for (int i = 0; i < filas; i++) {
        asignacion[i] = new int[columnas];
        for (int j = 0; j < columnas; j++) asignacion[i][j] = 0;
    }

    ejecutarHPDC(filas, columnas, costos, oferta, demanda, asignacion);
    mostrarResultados(filas, columnas, asignacion);
    liberarMemoria(filas, costos, oferta, demanda, asignacion);

    return 0;
}
