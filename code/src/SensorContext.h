#include "Client.h"
#include <queue>  
#include "Events.h"
#include <list>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <thread>

class SensorContext : public Client
{
public:
    SensorContext(int SensorKontextID, const char* SensorKontextName);
    ~SensorContext();

    void handleEvents() {}

private:
    std::vector<int> m_sensorEventIDs;
    const char* m_sensorKontextName;

    std::list<int> m_pieces;// wird mit Channel IDs  der Werkstücke gefüllt

    name_attach_t* m_kontextCHID;
    std::thread m_dispatchThread;
    std::thread m_subscriptionThread;

    void registerPiece(int coid);
    void unregisterPiece(int coid);
    void forwardEvent(int event_type, int value);
    void subscriptionRoutine();
    void forwardRoutine();
};
