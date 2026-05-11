/**
 * Un solo ejecutable con los ejemplos de semana14Extra (material Markdown).
 * Abrir esta carpeta en CLion como proyecto CMake y ejecutar el target semana14_ejemplos_extra.
 */

#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using std::cout;
using std::endl;
using std::make_unique;
using std::ostream;
using std::ostringstream;
using std::setfill;
using std::setw;
using std::string;
using std::to_string;
using std::unique_ptr;
using std::vector;

static void separador(ostream& os, const string& titulo) {
    os << "\n========== " << titulo << " ==========\n";
}

// --- 1. Singleton ---
namespace singleton {


} // namespace singleton

// --- 2. Adapter ---
// Sencilla
namespace adapter {

class ImpresoraVieja {
public:
    void imprimirLinea(const char* texto) { cout << "[LEGACY] " << texto << endl; }
};

class IImpresora {
public:
    virtual void imprimir(const string& s) = 0;
    virtual ~IImpresora() = default;
};

class ImpresoraAdapter : public IImpresora {
    ImpresoraVieja& vieja;

public:
    explicit ImpresoraAdapter(ImpresoraVieja& v) : vieja(v) {}
    void imprimir(const string& s) override { vieja.imprimirLinea(s.c_str()); }
};

class SensorLegacy {
public:
    int leerDistanciaCentesimas() { return 15025; }
};

class ISensorMetros {
public:
    virtual double distanciaMetros() = 0;
    virtual ~ISensorMetros() = default;
};

class SensorAdapter : public ISensorMetros {
    SensorLegacy& leg;

public:
    explicit SensorAdapter(SensorLegacy& l) : leg(l) {}
    double distanciaMetros() override { return leg.leerDistanciaCentesimas() / 100.0; }
};

class PasarelaAntigua {
public:
    void iniciar(const string& id) { (void)id; }
    bool confirmar(int centavos) { return centavos > 0; }
};

class IPago {
public:
    virtual bool cobrar(const string& ordenId, int centavos) = 0;
    virtual ~IPago() = default;
};

class PagoAdapter : public IPago {
    PasarelaAntigua& p;

public:
    explicit PagoAdapter(PasarelaAntigua& pa) : p(pa) {}
    bool cobrar(const string& ordenId, int centavos) override {
        p.iniciar(ordenId);
        return p.confirmar(centavos);
    }
};

class RelojFirmware {
public:
    int segundosDesdeMedianoche() const { return 3661; }
};

class IRelojLegible {
public:
    virtual string horaMinuto() const = 0;
    virtual ~IRelojLegible() = default;
};

class RelojAdapter : public IRelojLegible {
    const RelojFirmware& fw;

public:
    explicit RelojAdapter(const RelojFirmware& f) : fw(f) {}
    string horaMinuto() const override {
        int s = fw.segundosDesdeMedianoche();
        int h = (s / 3600) % 24;
        int m = (s / 60) % 60;
        ostringstream os;
        os << setfill('0') << setw(2) << h << ':' << setw(2) << m;
        return os.str();
    }
};

void ejecutar() {
    separador(cout, "Adapter — Ejemplo A (Impresora)");
    {
        ImpresoraVieja legacy;
        ImpresoraAdapter adapt(legacy);
        adapt.imprimir("Hola desde interfaz moderna");
    }

    separador(cout, "Adapter — Ejemplo B (Sensor m -> cm)");
    {
        SensorLegacy leg;
        SensorAdapter sa(leg);
        cout << "Distancia (m): " << sa.distanciaMetros() << endl;
    }

    separador(cout, "Adapter — Ejemplo C (Pago)");
    {
        PasarelaAntigua pas;
        PagoAdapter pa(pas);
        cout << "Cobro OK: " << pa.cobrar("ORD-1", 500) << endl;
    }

    separador(cout, "Adapter — Ejemplo D (Reloj HH:MM)");
    {
        RelojFirmware fw;
        RelojAdapter ra(fw);
        cout << "Hora legible: " << ra.horaMinuto() << endl;
    }
}

} // namespace adapter

// --- 3. Composite ---
namespace composite {


} // namespace composite

// --- 4. ISP ---
namespace isp {

class IEncendible {
public:
    virtual void encender() = 0;
    virtual ~IEncendible() = default;
};

class IRedInalambrica {
public:
    virtual void conectarWifi(const string& ssid) = 0;
    virtual ~IRedInalambrica() = default;
};

class ICamara {
public:
    virtual void grabarVideo(int segundos) = 0;
    virtual ~ICamara() = default;
};

class ISensorTemperatura {
public:
    virtual double leerTemperaturaCelsius() = 0;
    virtual ~ISensorTemperatura() = default;
};

class RelojPared : public IEncendible {
public:
    void encender() override { cout << "  Reloj: encendido\n"; }
};

class CamaraIp : public IEncendible, public IRedInalambrica, public ICamara {
public:
    void encender() override { cout << "  Camara: encendida\n"; }
    void conectarWifi(const string& ssid) override {
        cout << "  Camara: wifi " << ssid << endl;
    }
    void grabarVideo(int segundos) override {
        cout << "  Camara: grabando " << segundos << " s\n";
    }
};

class TermometroInteligente : public IEncendible, public ISensorTemperatura {
public:
    void encender() override { cout << "  Termometro: encendido\n"; }
    double leerTemperaturaCelsius() override { return 22.5; }
};

void clienteSoloTemperatura(ISensorTemperatura& s) {
    cout << "Temperatura C: " << s.leerTemperaturaCelsius() << endl;
}

void ejecutar() {
    separador(cout, "ISP — interfaces segregadas");
    RelojPared reloj;
    CamaraIp cam;
    TermometroInteligente term;
    reloj.encender();
    cam.encender();
    cam.conectarWifi("Aula-204");
    cam.grabarVideo(10);
    term.encender();
    clienteSoloTemperatura(term);
}

} // namespace isp

// --- 5. DIP ---
namespace dip {

class INotificador {
public:
    virtual void enviar(const string& msg) = 0;
    virtual ~INotificador() = default;
};

class NotificadorConsola : public INotificador {
public:
    void enviar(const string& msg) override { cout << "[CONSOLA] " << msg << endl; }
};

class NotificadorSmsFake : public INotificador {
public:
    void enviar(const string& msg) override { cout << "[SMS->555] " << msg << endl; }
};

class OrdenCompra {
    INotificador& notif;

public:
    explicit OrdenCompra(INotificador& n) : notif(n) {}
    void confirmar() { notif.enviar("Pedido OK"); }
};

void ejecutar() {
    separador(cout, "DIP — misma logica, distinta implementacion");
    NotificadorConsola c;
    NotificadorSmsFake s;
    OrdenCompra o1(c);
    OrdenCompra o2(s);
    o1.confirmar();
    o2.confirmar();
}

} // namespace dip

// --- 6. Abstract Factory ---
namespace abstract_factory {

void ejecutar() {
    separador(cout, "Abstract Factory — temas claro / oscuro");
    FabricaClara fc;
    FabricaOscura fo;
    montarPantalla(fc);
    montarPantalla(fo);

    separador(cout, "Abstract Factory — seleccion en tiempo de ejecucion");
    aplicarTemaUsuario(true);
    aplicarTemaUsuario(false);
}

} // namespace abstract_factory

// --- 7. Factory Method ---
namespace factory_method {

void ejecutar() {
    separador(cout, "Factory Method — editores y documentos");
    EditorPdf ep;
    EditorTexto et;
    EditorHtml eh;
    usuarioCreaNuevo(ep);
    usuarioCreaNuevo(et);
    usuarioCreaNuevo(eh);
}

} // namespace factory_method

int main() {
    cout << "Semana 14 extra — demostraciones en un solo ejecutable\n";

    singleton::ejecutar();
    adapter::ejecutar();
    composite::ejecutar();
    isp::ejecutar();
    dip::ejecutar();
    abstract_factory::ejecutar();
    factory_method::ejecutar();

    separador(cout, "Fin");
    return 0;
}
