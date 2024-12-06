#ifndef SRC_SENSOR_CONTEXT_
#define SRC_SENSOR_CONTEXT_

#include <queue>  
#include "Events.h"
#include <list>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <thread>
#include "DispatcherClient.h"

class SensorContext : public DispatcherClient
{
public:
    SensorContext(std::vector<int> sensorEventIDs, const char* sensorContextGNSName, ErrorPayload::Positions sensorPosition);
    ~SensorContext();

    bool checkIfClear();

private:
    std::vector<int> m_sensorEventIDs;
    const char* m_sensorContextGNSName;
    ErrorPayload::Positions m_sensorPosition;

    std::list<int> m_pieces;// wird mit Channel IDs der Werkstücke gefüllt

    name_attach_t* m_contextCHID;
    std::thread m_dispatchThread;
    std::thread m_subscriptionThread;

    bool m_sensorBlocked;
    bool m_errorState;

    void registerPiece(int coid);
    void unregisterPiece(int coid);
    void forwardEvent(int eventType, int value);
    void subscriptionRoutine();
    void forwardingEventRoutine();
};

struct SensorContextReferences{
	SensorContext *lb1;
	SensorContext *lb2;
	SensorContext *lb3;
	SensorContext *lb4;
	SensorContext *heightSensor;
};

#endif
