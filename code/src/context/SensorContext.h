#ifndef SRC_SENSOR_CONTEXT_
#define SRC_SENSOR_CONTEXT_

#include <queue>  
#include <list>
#include <sys/neutrino.h>
#include <sys/dispatch.h>
#include <thread>
#include "../DispatcherClient.h"
#include "../Events.h"

class SensorContext : public DispatcherClient
{
public:
    SensorContext(std::vector<int> sensorEventIDs, const char* sensorContextGNSName, ErrorPayload::Positions sensorPosition);
    ~SensorContext();

    bool checkIfClear();

protected:
    std::vector<int> m_sensorEventIDs;
    const char* m_sensorContextGNSName;
    ErrorPayload::Positions m_sensorPosition;

    std::list<int> m_pieces;// wird mit Channel IDs der Werkstücke gefüllt

    name_attach_t* m_contextCHID;
    std::thread m_dispatchThread;
    std::thread m_subscriptionThread;

    bool m_sensorBlocked;

    void registerPiece(int coid);
    void unregisterPiece(int coid);
    void forwardEvent(Event event);
    void subscriptionRoutine();
    void forwardingEventRoutine();

    virtual void onEvent(Event event);
    virtual void onErrorClr();
    bool m_errorState;
    void setSensorBlockedHeightSample(Event event);
};

struct SensorContextReferences{
	SensorContext *lb1;
	SensorContext *lb2;
	SensorContext *lb3;
	SensorContext *lb4;
	SensorContext *metalDetector;
	SensorContext *heightSensor;
};

#endif
