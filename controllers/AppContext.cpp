#include "AppContext.h"

void AppContext::runScheduledChecks()
{
    permits->expireOldPermits();
    violations->closeExpiredAppealWindows();
    appeals->sendOverdueReminders();
    waitingList->checkExpiredOffers();
}
