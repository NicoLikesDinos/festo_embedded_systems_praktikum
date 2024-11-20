#include "Client.h"
#include "Bauteil.h"
#include <queue>  
#include "Events.h"
#include <list>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <thread>

class SensorKontext : public Client
{
public:
    SensorKontext : public Client(int SensorKontextID, const char* SensorKontextName);
    ~SensorKontext : public Client();

protected:
   
private:

    name_attach_t m_kontextCHID;
    std::thread m_dispatchThread;
    std::thread m_subscriptionThread;
    std::list<int> m_pieces;// wird mit Channel IDs  der Werkstücke gefüllt
    void registerPiece(int coid);// coid von werkstück
    void unregisterPiece(int coid);
    void dispatchEvent(int event_type, int value);
    void subscriptionRoutine();
    void dispatchRoutine();
};

