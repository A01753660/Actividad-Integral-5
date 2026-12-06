// Actividad 5.2 - Actividad Integral de Mapas
// Cuenta los accesos cercanos (a menos de 30 segundos) a cada dominio destino
// de la bitacora usando un unordered_map y muestra los 10 dominios con mas
// accesos cercanos.
// Equipo 1
// Alan Farid Hernandez Sanmartin - A01753660
// Alejandro Sanchez Calderon - A01754913
// Fecha: 05-12-2026

#include <iostream>
#include <fstream>
#include <sstream>
#include <ctime>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>
#include <unordered_map>

using namespace std;

// Bitacora de la Actividad Integral 1, ordenada por fecha y hora
const string INPUT_FILE = "bitacora_ordenada.csv";

// Numero de los campos que conforman un evento de la bitacora
const int FIELD_COUNT = 8;

// Posiciones de la fecha, la hora y el dominio destino en cada linea
const int DATE_FIELD = 0;
const int TIME_FIELD = 1;
const int DOMAIN_FIELD = 7;

// Valor de la bitacora para un evento sin dominio destino
const string NO_DOMAIN = "-";

// Segundos maximos entre dos accesos para considerarlos cercanos
const double NEAR_SECONDS = 30.0;

// Numero de dominios a mostrar
const int TOP_COUNT = 10;

// Datos de un evento que se usan para contar los accesos cercanos
struct Event {
	time_t timestamp = 0;
	string destinationDomain = "";
};

// Convierte la fecha y la hra de la bitacora en un time_t.
// Parametros:
//	date: fecha en formato "dd-mm-aaaa".
//	time: hora en formato "hh:mm:ss".
// Retorno:
//	La fecha y hora como time_t.
time_t parseTimestamp(const string &date, const string &time) {
	tm timestamp = {};
	int day = 0;
	int month = 0;
	int year = 0;
	int hour = 0;
	int minute = 0;
	int second = 0;
	char separator = ' ';

	istringstream dateStream(date);
	dateStream >> day >> separator >> month >> separator >> year;

	istringstream timeStream(time);
	timeStream >> hour >> separator >> minute >> separator >> second;

	timestamp.tm_year = year - 1900;
	timestamp.tm_mon = month - 1;
	timestamp.tm_mday = day;
	timestamp.tm_hour = hour;
	timestamp.tm_min = minute;
	timestamp.tm_sec = second;
	timestamp.tm_isdst = -1;

	return mktime(&timestamp);
}

// Convierte una linea de la bitacora en un evento.
// Parametros:
//	line: linea de la bitacora.
//	logEvent: evento donde se guardan los datos.
// Retorno:
//	true si la linea tenia los 8 campos, false si no.
bool parseEvent(const string &line, Event &logEvent) {
	istringstream stream(line);
	string fields[FIELD_COUNT] = {};

	for (int i = 0; i < FIELD_COUNT; i++) {
		if (!getline(stream, fields[i], ',')) {
			return false;
		}
	}

	// El dominio es el ultimo campo; se quita el '\r' de los archivos de Windows
	if (!fields[DOMAIN_FIELD].empty() && fields[DOMAIN_FIELD].back() == '\r') {
		fields[DOMAIN_FIELD].pop_back();
	}

	logEvent.timestamp = parseTimestamp(fields[DATE_FIELD], fields[TIME_FIELD]);
	logEvent.destinationDomain = fields[DOMAIN_FIELD];

	return true;
}

// Lee la bitacora y cuenta los accesos cercanos de cada dominio destino.
// El mapa guarda por dominio su acceso mas reciente y su contador. Los
// eventos sin dominio destino no se cuentan.
// Parametros:
//	filename: nombre de la bitácora.
//	acceses: mapa de dominio a (acceso mas reciente, accesos cercanos).
// Retorno:
//	true si se pudo abrir el archivo, false si no.
bool countNearAccesses(const string &filename,
		unordered_map<string, pair<time_t, int>> &accesses) {
	ifstream file(filename);

	if (!file.is_open()) {
		cerr << "Error: no se pudo abrir el archivo '" << filename << "'\n";
		return false;
	}

	string line = "";
	while (getline(file, line)) {
		Event logEvent = {};
		if (!line.empty() && parseEvent(line, logEvent)
				&& logEvent.destinationDomain != NO_DOMAIN) {
			string domain = logEvent.destinationDomain;
			if (accesses.count(domain) == 0) {
				accesses[domain] = pair<time_t, int>{logEvent.timestamp, 0};
			} else {
				double seconds = difftime(logEvent.timestamp, accesses[domain].first);
				if (seconds <= NEAR_SECONDS) {
					accesses[domain].second++;
				}
				accesses[domain].first = logEvent.timestamp;
			}
		}
	}

	file.close();
	return true;
}

// Indica si un dominio va antes que otro en el ranking: primero el de mas
// accesos cercanos y, si empatan, el que va primero en orden alfabetico.
// Parametros:
//	first: primer par (dominio, accesos cercanos).
//	second: segundo par (dominio, accesos cercanos).
// Retorno:
//	true si first va antwes que second, false si no.
bool hasMoreAccesses(const pair<string, int> &first,
		const pair<string, int> &second) {
	if (first.second != second.second) {
		return first.second > second.second;
	}
	return first.first < second.first;
}

// Obtiene los dominios con mas accesos cercanos.
// Parametros:
//	accesses: mapa con los accesos de cada dominio.
//	n: numero de dominios a obtener.
// Retorno:
//	Vector con hasta n pares (dominio, accesos cercanos), de mayor a menor.
vector<pair<string, int>> getTopDomains(
		const unordered_map<string, pair<time_t, int>> &accesses, int n) {
	vector<pair<string, int>> ranking{};
	for (const auto &entry : accesses) {
		ranking.push_back(pair<string, int>{entry.first, entry.second.second});
	}

	sort(ranking.begin(), ranking.end(), hasMoreAccesses);

	int total = ranking.size();
	if (total > n) {
		ranking.resize(n);
	}
	return ranking;
}

// Muestra el ranking de dominios con sus accesos cercanos.
// Parametros:
//	ranking: pares (dominio, accesos cercanos) ordenados de mayor a menor.
void printTopDomains(const vector<pair<string, int>> &ranking) {
	int position = 1;
	for (const auto &entry : ranking) {
		cout << position << ". " << entry.first << ": " << entry.second << "\n";
		position++;
	}
}

// Cuenta los accesos cercanos por dominio y muestra los 10 con mas accesos.
// Retorno:
//	0 si todo salio bien, 1 si no se pudo leer la bitacora.
int main() {
	unordered_map<string, pair<time_t, int>> accesses{};

	cout << "Leyendo bitacora '" << INPUT_FILE << "'...\n";
	if (!countNearAccesses(INPUT_FILE, accesses) || accesses.empty()) {
		cout << "No se registraron eventos. Verifica el nombre del archivo.\n";
		return 1;
	}
	cout << "Dominios destino distintos: " << accesses.size() << "\n";

	cout << "\nDominios con mas accesos cercanos:\n";
	printTopDomains(getTopDomains(accesses, TOP_COUNT));

	return 0;
}
