#include "Client.h"
#include <queue>  
#include "Events.h"
#include <list>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <thread>

class SensorKontext : public Client
{
public:
    SensorKontext(int SensorKontextID, const char* SensorKontextName);
    ~SensorKontext();

    void handleEvents() {}

private:
    int m_sensorKontextID;
    const char* m_sensorKontextName;
    name_attach_t* m_kontextCHID;
    std::thread m_dispatchThread;
    std::thread m_subscriptionThread;
    std::list<int> m_pieces;// wird mit Channel IDs  der Werkstücke gefüllt
    void registerPiece(int coid);
    void unregisterPiece(int coid);
    void forwardEvent(int event_type, int value);
    void subscriptionRoutine();
    void forwardRoutine();
};
