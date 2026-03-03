#include <iostream>
#include <vector>
#include <random>
#include <iomanip>

using namespace std;

class Buscaminas
{
private:
	vector<vector<char>> tablero_;
	vector<vector<char>> tablero_oculto_;
	vector<vector<bool>> casillas_reveladas_;
	int tam_tablero_;
	int n_minas_;
	bool mina_descubierta_;
	bool todas_casillas_sin_mina_reveladas_;

public:
	Buscaminas(int tam, int n_minas) : tam_tablero_(tam), n_minas_(n_minas), mina_descubierta_(false), todas_casillas_sin_mina_reveladas_(false)
	{
		if (n_minas_ > tam_tablero_ * tam_tablero_) n_minas_ = tam_tablero_ + 1;
		tablero_.resize(tam_tablero_);
		tablero_oculto_.resize(tam_tablero_);
		casillas_reveladas_.resize(tam_tablero_);
		for (int i = 0; i < tam_tablero_; i++)  // inicializo tamaño del tablero
		{
			tablero_[i].resize(tam_tablero_);
			tablero_oculto_[i].resize(tam_tablero_);
			casillas_reveladas_[i].resize(tam_tablero_);
		}

		for (int i = 0; i < tam_tablero_; i++)  // inicializo todas las posiciones del tablero con una almohadilla
		{
			for (int j = 0; j < tam_tablero_; j++)
			{
				tablero_[i][j] = '#';
				tablero_oculto_[i][j] = '#';
				casillas_reveladas_[i][j] = false;
			}
		}
		asignar_minas_aleatoriamente(); // asigno aleatoriamente minas
		asignar_numeros(); // asigno numeros a las casillas segun las minas que haya alrededor de cada casilla
	}
	void asignar_minas_aleatoriamente(void)
	{
		random_device rd;
		default_random_engine gen(rd()); // generador números aleatorios
		uniform_int_distribution<> distribucion(0, tam_tablero_ - 1); // el número aleatorio está entre 0 y el tamaño del tablero menos 1

		int minas_colocadas = 0; // contador de minas colocadas en el tablero aleatoriamente

		while (minas_colocadas < n_minas_) // coloco minas aleatoriamente hasta que el numero de minas colocadas sea n_minas_
		{
			int fila = distribucion(gen);
			int columna = distribucion(gen);
			if (tablero_[fila][columna] != 'M')
			{
				tablero_[fila][columna] = 'M';
				minas_colocadas++;
			}
		}
	}
	void asignar_numeros(void)
	{
		for (int i = 0; i < tam_tablero_; i++)
		{
			for (int j = 0; j < tam_tablero_; j++)
			{
				if (i == 0 and j == 0)			// caso esquina superior izquierda del tablero
				{
					if (tablero_[i][j] != 'M')	// si esquina supeior izquierda no tiene mina
					{
						int cont = 0;
						for (int k = 0; k < 2; k++)
						{
							for (int l = 0; l < 2; l++)
							{
								if (not(k == 0 and l == 0))
								{
									if (tablero_[k][l] == 'M') cont++;
								}
							}
						}
						tablero_[i][j] = '0' + cont;
					}
				}
				else if (i == 0 and (j > 0 and j < tam_tablero_ - 1)) // caso primera fila sin contar las esquinas
				{
					if (tablero_[i][j] != 'M') // si casilla actual no tiene mina
					{
						int cont = 0;
						for (int fila = i; fila <= i + 1; fila++)
						{
							for (int columna = j - 1; columna <= j + 1; columna++)
							{
								if (not (fila == i and columna == j))
								{
									if (tablero_[fila][columna] == 'M') cont++;
								}
							}
						}
						tablero_[i][j] = '0' + cont;
					}
				}
				else if (i == 0 and j == tam_tablero_ - 1)		// caso esquina superior derecha del tablero
				{
					if (tablero_[i][j] != 'M')	// si esquina supeior derecha no tiene mina
					{
						int cont = 0;
						for (int fila = i; fila <= i + 1; fila++)
						{
							for (int columna = tam_tablero_ - 2; columna < tam_tablero_; columna++)
							{
								if (not(fila == 0 and columna == tam_tablero_ - 1))
								{
									if (tablero_[fila][columna] == 'M') cont++;
								}
							}
						}
						tablero_[i][j] = '0' + cont;
					}
				}
				else if ((i > 0 and i < tam_tablero_ - 1) and j == 0)	// caso lateral izquierdo del tablero
				{
					if (tablero_[i][j] != 'M')	// si lateral izquierdo no tiene mina
					{
						int cont = 0;
						for (int fila = i - 1; fila <= i + 1; fila++)
						{
							for (int columna = j; columna <= j + 1; columna++)
							{
								if (not(fila == i and columna == j))
								{
									if (tablero_[fila][columna] == 'M') cont++;
								}
							}
						}
						tablero_[i][j] = '0' + cont;
					}
				}
				else if ((i > 0 and i < tam_tablero_ - 1) and (j > 0 and j < tam_tablero_ - 1))		// caso zona del medio del tablero
				{
					if (tablero_[i][j] != 'M')	// si casilla dentro de la zona del medio del tablero no tiene mina
					{
						int cont = 0;
						for (int fila = i - 1; fila <= i + 1; fila++)
						{
							for (int columna = j - 1; columna <= j + 1; columna++)
							{
								if (not(fila == i and columna == j))
								{
									if (tablero_[fila][columna] == 'M') cont++;
								}
							}
						}
						tablero_[i][j] = '0' + cont;
					}
				}
				else if ((i > 0 and i < tam_tablero_ - 1) and j == tam_tablero_ - 1)	// caso lateral derecho del tablero
				{
					if (tablero_[i][j] != 'M')	// si lateral derecho no tiene mina
					{
						int cont = 0;
						for (int fila = i - 1; fila <= i + 1; fila++)
						{
							for (int columna = j - 1; columna <= j; columna++)
							{
								if (not(fila == i and columna == j))
								{
									if (tablero_[fila][columna] == 'M') cont++;
								}
							}
						}
						tablero_[i][j] = '0' + cont;
					}
				}
				else if (i == tam_tablero_ - 1 and j == 0)		// caso esquina inferior izquierda del tablero
				{
					if (tablero_[i][j] != 'M')	// si esquina inferior izquierda no tiene mina
					{
						int cont = 0;
						for (int fila = i - 1; fila <= i; fila++)
						{
							for (int columna = j; columna <= j + 1; columna++)
							{
								if (not(fila == i and columna == 0))
								{
									if (tablero_[fila][columna] == 'M') cont++;
								}
							}
						}
						tablero_[i][j] = '0' + cont;
					}
				}
				else if (i == tam_tablero_ - 1 and (j > 0 and j < tam_tablero_ - 1)) // caso ultima fila sin contar las esquinas
				{
					if (tablero_[i][j] != 'M') // si casilla actual no tiene mina
					{
						int cont = 0;
						for (int fila = i - 1; fila <= i; fila++)
						{
							for (int columna = j - 1; columna <= j + 1; columna++)
							{
								if (not (fila == i and columna == j))
								{
									if (tablero_[fila][columna] == 'M') cont++;
								}
							}
						}
						tablero_[i][j] = '0' + cont;
					}
				}
				else if (i == tam_tablero_-1 and j == tam_tablero_ - 1)		// caso esquina inferior derecha del tablero
				{
					if (tablero_[i][j] != 'M')	// si esquina inferior derecha no tiene mina
					{
						int cont = 0;
						for (int fila = i - 1; fila <= i; fila++)
						{
							for (int columna = j - 1; columna <= j; columna++)
							{
								if (not(fila == i and columna == j))
								{
									if (tablero_[fila][columna] == 'M') cont++;
								}
							}
						}
						tablero_[i][j] = '0' + cont;
					}
				}
			}
		}
	}
	void revelar(int i, int j) {
		// Comprobar límites
		if (i < 0 || i >= tam_tablero_ || j < 0 || j >= tam_tablero_)
			return;

		// Si ya está revelada, no hacemos nada
		if (casillas_reveladas_[i][j])
			return;

		casillas_reveladas_[i][j] = true;

		// Si no es '0', solo revelamos esta casilla
		if (tablero_[i][j] != '0')
			return;

		// Si es '0', expandimos a los vecinos
		for (int di = -1; di <= 1; di++) 
		{
			for (int dj = -1; dj <= 1; dj++) 
			{
				if (di == 0 and dj == 0) continue;
				revelar(i + di, j + dj);
			}
		}
	}
	friend ostream& operator<<(ostream& os, Buscaminas& bm)
	{
		os << setw(4);
		for (int i = 0; i < bm.tam_tablero_; i++)
		{
			os << i << setw(4);
		}
		os << endl;
		os << setw(4);
		for (int i = 0; i < bm.tam_tablero_; i++)
		{
			os << "_" << setw(4);
		}
		os << endl << endl << endl;

		for (int i = 0; i < bm.tam_tablero_; i++)	// tablero oculto
		{
			os << setw(4);
			for (int j = 0; j < bm.tam_tablero_; j++)
			{
				os << bm.tablero_oculto_[i][j] << setw(4);
			}
			os << setw(7) << "| " << i;
			os << endl << endl;
		}

		return os;
	}
	bool check_juego_finalizado(void)
	{
		for (int i = 0; i < tam_tablero_; i++)
		{
			for (int j = 0; j < tam_tablero_; j++)
			{
				if (casillas_reveladas_[i][j] and tablero_[i][j] == 'M')
				{
					mina_descubierta_ = true;
					return true;
				}
			}
		}

		int n_casillas_reveladas_sin_mina = 0;
		int n_casillas_con_bandera_por_mina = 0;
		for (int i = 0; i < tam_tablero_; i++)
		{
			for (int j = 0; j < tam_tablero_; j++)
			{
				if (casillas_reveladas_[i][j] and tablero_[i][j] != 'M') n_casillas_reveladas_sin_mina++;
				else if (not(casillas_reveladas_[i][j]) and tablero_[i][j] == 'M' and tablero_oculto_[i][j] == 'B') n_casillas_con_bandera_por_mina++;
			}
		}

		if ((n_casillas_reveladas_sin_mina == (tam_tablero_ * tam_tablero_ - n_minas_)) and n_casillas_con_bandera_por_mina == n_minas_)
		{
			todas_casillas_sin_mina_reveladas_ = true;
			return true;
		}

		return false;
	}
	int get_tam_tablero(void) const
	{
		return tam_tablero_;
	}
	void colocar_bandera(int fila, int columna)
	{
		tablero_oculto_[fila][columna] = 'B';
	}
	void actualizar_tablero_juego (void)
	{
		for (int i = 0; i < tam_tablero_; i++)
		{
			for (int j = 0; j < tam_tablero_; j++)
			{
				if (casillas_reveladas_[i][j])
				{
					tablero_oculto_[i][j] = tablero_[i][j];
				}
			}
		}
	}
	bool get_mina_encontrada(void) const
	{
		return mina_descubierta_;
	}
	bool get_todas_casillas_sin_mina_reveladas(void) const
	{
		return todas_casillas_sin_mina_reveladas_;
	}
};
int main()
{
	int tam_tablero;
	int n_minas;
	cout << "Introduce tamaño del tablero: ";
	cin >> tam_tablero;
	cout << endl << "Introduce numero de minas: ";
	cin >> n_minas;
	cout << endl;
	Buscaminas juego(tam_tablero,n_minas);

	cout << endl << "JUEGO DEL BUSCAMINAS" << endl;

	while (not(juego.check_juego_finalizado()))
	{
		int fila = 0;
		int columna = 0;
		do
		{
			cout << endl << "Introducir fila: ";
			cin >> fila;
			cout << endl << "Introducir columna: ";
			cin >> columna;
		} 
		while ((fila <0 or fila>juego.get_tam_tablero() - 1) or (columna <0 or columna>juego.get_tam_tablero() - 1));
		
		cout << endl << "¿Revelar casilla (1) o colocar bandera en casilla (2) ? : ";
		int opcion = 0;
		cin >> opcion;
		switch (opcion)
		{
		case 1: juego.revelar(fila, columna);
			juego.actualizar_tablero_juego();
			break;
		case 2: juego.colocar_bandera(fila, columna);
			break;
		default:
			break;
		}
		cout << endl << juego;
	}
	if (juego.get_mina_encontrada())
	{
		cout << endl << "JUEGO FINALIZADO POR CLICKAR MINA. HAS PERDIDO.";
	}
	else if (juego.get_todas_casillas_sin_mina_reveladas())
	{
		cout << endl << "JUEGO FINALIZADO POR REVELAR TODAS LAS CASILLAS SIN MINA. HAS GANADO.";
	}
}