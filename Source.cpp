#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
using namespace std;
// Foundation: Text utilities and shared records
class word {
    char* payload;
    size_t charcount;
    void copytext(const char* subject, size_t extent) {
        if (extent == static_cast<size_t>(-1)) {

            cerr << "Text too large\n";
            exit(EXIT_FAILURE);
        }
        char* entry = new char[extent + 1];
        for (size_t indexer = 0; indexer < extent; indexer++)
            entry[indexer] = subject[indexer];
        entry[extent] = 0;
        delete[] payload;
        payload = entry;
        charcount = extent;
    }
public:
    static const size_t missingposition = static_cast<size_t>(-1);

    word() : payload(new char[1]), charcount(0) { payload[0] = 0; }
    word(const char* subject) : payload(0), charcount(0) { copytext(subject, strlen(subject)); }
    word(const word& subject) : payload(0), charcount(0) { copytext(subject.payload, subject.charcount); }
    ~word() { delete[] payload; }
    word& operator=(const word& subject) {

        if (this != &subject) copytext(subject.payload, subject.charcount);
        return *this;
    }

    size_t characterlength() const { return charcount; }
    word(char character) : payload(new char[2]), charcount(1) {
        payload[0] = character; payload[1] = 0;
    }
    size_t textsize() const { return charcount; }
    bool hasnocharacters() const { return charcount == 0; }
    const char* characters() const { return payload; }
    char& operator[](size_t indexer) { return payload[indexer]; }
    char operator[](size_t indexer) const { return payload[indexer]; }
    word slicetext(size_t positionstart, size_t extent = missingposition) const
    {

        if (positionstart > charcount) positionstart = charcount;
        if (extent > charcount - positionstart)
            extent = charcount - positionstart;
        word subject; subject.copytext(payload + positionstart, extent);
        return subject;
    }
    size_t locate(char character, size_t positionstart = 0) const {
        for (size_t indexer = positionstart; indexer < charcount; indexer++)
            if (payload[indexer] == character) return indexer;
        return missingposition;
    }

    size_t locate(const word& subject, size_t positionstart = 0) const {
        if (positionstart > charcount || subject.charcount > charcount - positionstart) return missingposition;
        for (size_t indexer = positionstart; indexer <= charcount - subject.charcount; indexer++) {
            size_t offsetter = 0;
            while (offsetter < subject.charcount && payload[indexer + offsetter] == subject.payload[offsetter]) offsetter++;
            if (offsetter == subject.charcount) return indexer;
        }
        return missingposition;
    }
    void excisefrom(size_t positionstart, size_t extent = missingposition) {
        if (positionstart >= charcount) return;
        if (extent > charcount - positionstart) extent = charcount - positionstart;
        for (size_t indexer = positionstart; indexer + extent <= charcount; indexer++) payload[indexer] = payload[indexer + extent];
        charcount -= extent;
    }

    word& operator+=(const word& subject) { extendtext(subject.payload, subject.charcount); return *this; }
    void extendtext(const char* subject, size_t tally) {
        const size_t sizelimit = static_cast<size_t>(-1);
        if (charcount == sizelimit || tally > sizelimit - charcount - 1) {
            cerr << "Text too large\n"; exit(EXIT_FAILURE);
        }
        size_t extent = charcount + tally;
        char* entry = new char[extent + 1];

        memcpy(entry, payload, charcount);
        memcpy(entry + charcount, subject, tally);
        entry[extent] = 0; delete[] payload; payload = entry; charcount = extent;
    }

    friend bool operator==(const word& leftoperand, const word& rightoperand) {
        if (leftoperand.charcount != rightoperand.charcount) return false;
        for (size_t indexer = 0; indexer < leftoperand.charcount; indexer++)
            if (leftoperand.payload[indexer] != rightoperand.payload[indexer]) return false;
        return true;
    }
    friend bool operator!=(const word& leftoperand, const word& rightoperand) { return !(leftoperand == rightoperand); }
    friend bool operator<(const word& leftoperand, const word& rightoperand) {
        size_t extent = leftoperand.charcount < rightoperand.charcount ? leftoperand.charcount : rightoperand.charcount;

        for (size_t indexer = 0; indexer < extent; indexer++)
            if (leftoperand.payload[indexer] != rightoperand.payload[indexer])
                return static_cast<unsigned char>(leftoperand.payload[indexer]) < static_cast<unsigned char>(rightoperand.payload[indexer]);
        return leftoperand.charcount < rightoperand.charcount;

    }
    friend bool operator>(const word& leftoperand, const word& rightoperand) { return rightoperand < leftoperand; }
    friend word operator+(word leftoperand, const word& rightoperand) {
        leftoperand += rightoperand;
        return leftoperand;
    }
    friend ostream& operator<<(ostream& destinationstream, const word& subject) { return destinationstream << subject.payload; }
};

istream& readrecord(istream& in, word& subject) {
    subject = "";
    char storage[512] = {};
    size_t extent = 0;
    char character = 0;
    bool matched = false;
    while (in.get(character)) {
        matched = true;
        if (character == '\n') break;
        storage[extent++] = character;
        if (extent == sizeof(storage)) {
            subject.extendtext(storage, extent);
            extent = 0;
        }
    }
    if (extent) subject.extendtext(storage, extent);
    if (matched && in.eof())
        in.clear();
    return in;
}

struct flight {
    word flightcode, aircrafttype, carrier, departurecity, arrivalcity; int occupants, fuelremaining; word zone, landingstrip;
    int arrivaltick, urgency; word captain, condition; int alarmtick, timewindow; word adversary;
    int disruptionstart, disruptionend, disruptionweight; bool blockedlink;
    flight() {
        occupants = 0; fuelremaining = 0; arrivaltick = 0; urgency = 9; condition = "active"; alarmtick = 0; timewindow = 8;
        disruptionstart = -1; disruptionend = -1; disruptionweight = 0; blockedlink = false;
    }
};

struct crew {
    word identifier, label, duty, assignedflight;
};

word urgencylabel(int entry) {
    const char* sectorlabels[] = { "Unknown", "War",     "Hijack",  "Cyber",      "Missing",
                           "Fuel",    "Medical", "Weather", "Mechanical", "Normal" };
    return entry >= 1 && entry <= 9 ? sectorlabels[entry] : sectorlabels[0];
}

int urgencydeadline(int entry) {
    const int timewindows[] = { 8, 2, 3, 2, 8, 5, 4, 4, 5, 8 };
    return entry >= 1 && entry <= 9 ? timewindows[entry] : 8;
}

word formatinteger(int quantity) {
    if (quantity == 0) return "0";
    bool isnegative = false;
    if (quantity < 0) {
        isnegative = true; quantity = -quantity;
    }
    word outcome = "";
    while (quantity > 0) {
        char numeral = (char)('0' + quantity % 10); outcome = numeral + outcome; quantity = quantity / 10;
    }
    if (isnegative) outcome = "-" + outcome;
    return outcome;
}

int parseinteger(word content, bool& validnumber) {
    validnumber = false; int indexer = 0, outcome = 0; bool isnegative = false;
    while (indexer < (int)content.characterlength() && content[indexer] == ' ') indexer++;
    if (indexer < (int)content.characterlength() && content[indexer] == '-') {
        isnegative = true; indexer++;
    }
    int digitcount = 0;
    while (indexer < (int)content.characterlength() && content[indexer] >= '0' && content[indexer] <= '9') {
        outcome = outcome * 10 + (content[indexer] - '0'); indexer++; digitcount++;
    }
    while (indexer < (int)content.characterlength() && (content[indexer] == ' ' || content[indexer] == '\r')) indexer++;
    if (digitcount == 0 || indexer != (int)content.characterlength() || digitcount > 9) return 0;
    validnumber = true;
    if (isnegative) outcome = -outcome;
    return outcome;
}

word stripwhitespace(word content) {
    int beginindex = 0;
    int lastindex = (int)content.characterlength() - 1;
    while (beginindex <= lastindex && (content[beginindex] == ' ' || content[beginindex] == '\t' || content[beginindex] == '\r')) beginindex++;
    while (lastindex >= beginindex && (content[lastindex] == ' ' || content[lastindex] == '\t' || content[lastindex] == '\r')) lastindex--;
    if (beginindex > lastindex) return "";
    return content.slicetext(beginindex, lastindex - beginindex + 1);
}

word uppercasetext(word content) {
    for (int indexer = 0; indexer < (int)content.characterlength(); indexer++)
        if (content[indexer] >= 'a' && content[indexer] <= 'z') content[indexer] = (char)(content[indexer] - 'a' + 'A');
    return content;
}

bool hasprefix(word content, word leadingtext) {
    if (leadingtext.characterlength() > content.characterlength()) return false;
    return content.slicetext(0, leadingtext.characterlength()) == leadingtext;
}

word prompttext(word request) {
    cout << request; word recordline;
    if (!readrecord(cin, recordline)) {
        cout << "\nInput ended. Closing MayDay-404.\n"; exit(0);
    }
    if (recordline.characterlength() >= 3 && (unsigned char)recordline[0] == 0xEF && (unsigned char)recordline[1] == 0xBB &&
        (unsigned char)recordline[2] == 0xBF)
        recordline = recordline.slicetext(3);
    return stripwhitespace(recordline);
}

int promptinteger(word request) {
    word recordline = prompttext(request); bool validnumber = false; int quantity = parseinteger(recordline, validnumber);
    if (!validnumber) return -1;
    return quantity;
}

int splitrecord(word recordline, word fields[], int fieldlimit) {
    int tally = 0;
    word cursor = "";
    for (int indexer = 0; indexer < (int)recordline.characterlength(); indexer++) {
        if (recordline[indexer] == '|') {
            if (tally < fieldlimit) fields[tally] = stripwhitespace(cursor);
            tally++; cursor = "";
        }
        else {
            cursor += recordline[indexer];
        }
    }

    if (tally < fieldlimit) fields[tally] = stripwhitespace(cursor);
    tally++;
    if (tally > fieldlimit) tally = fieldlimit;
    return tally;
}

word formatcolumn(word content, int columnwidth) {
    if ((int)content.characterlength() > columnwidth) return content.slicetext(0, columnwidth);
    while ((int)content.characterlength() < columnwidth) content += " ";
    return content;
}

// Module 1: AIRCRAFT AND CREW REGISTRY

class flighthash {
private:
    static const int bucketcount = 101;
    word lookupkeys[bucketcount];
    flight* entries[bucketcount];
    int bucketstate[bucketcount], storedcount, collisiontotal, maxprobes;

    int computebucket(word lookupkey) {
        int bucketnumber = 0;
        for (int indexer = 0; indexer < (int)lookupkey.characterlength(); indexer++)
            bucketnumber = (bucketnumber * 31 + (unsigned char)lookupkey[indexer]) % bucketcount;
        return bucketnumber;
    }
public:
    flighthash() {
        resetstorage();
    }
    void resetstorage() {
        for (int indexer = 0; indexer < bucketcount; indexer++) {
            lookupkeys[indexer] = ""; entries[indexer] = nullptr; bucketstate[indexer] = 0;
        }
        storedcount = 0; collisiontotal = 0; maxprobes = 0;
    }
    bool storeentry(word flightcode, flight* payload) {
        if (storedcount >= bucketcount || locate(flightcode) != nullptr) return false;
        int slotindex = computebucket(flightcode); int attempts = 0;
        while (bucketstate[slotindex] == 1) {
            slotindex = (slotindex + 1) % bucketcount;
            attempts++; collisiontotal++;
        }
        lookupkeys[slotindex] = flightcode; entries[slotindex] = payload; bucketstate[slotindex] = 1; storedcount++;
        if (attempts > maxprobes) maxprobes = attempts;
        return true;
    }
    flight* locate(word flightcode) {
        int slotindex = computebucket(flightcode); int inspected = 0;
        while (bucketstate[slotindex] != 0 && inspected < bucketcount) {
            if (bucketstate[slotindex] == 1 && lookupkeys[slotindex] == flightcode) return entries[slotindex];
            slotindex = (slotindex + 1) % bucketcount; inspected++;
        }
        return nullptr;
    }
    bool discardentry(word flightcode) {
        int slotindex = computebucket(flightcode); int inspected = 0;
        while (bucketstate[slotindex] != 0 && inspected < bucketcount) {
            if (bucketstate[slotindex] == 1 && lookupkeys[slotindex] == flightcode) {
                bucketstate[slotindex] = 2; lookupkeys[slotindex] = ""; entries[slotindex] = nullptr; storedcount--;
                return true;
            }
            slotindex = (slotindex + 1) % bucketcount; inspected++;
        }
        return false;
    }
    void printbucketstats() {
        cout << "\n Hash Table Statistics\n"; cout << "Table size: " << bucketcount << "\n";
        cout << "Stored flights: " << storedcount << "\n";
        cout << "Load factor: " << (double)storedcount / bucketcount << "\n";
        cout << "Total collisions: " << collisiontotal << "\n";
        cout << "Longest probe chain: " << maxprobes << "\n";
    }
};
struct flightnode {
    flight* payload; flightnode* following;
    flightnode() : payload(nullptr), following(nullptr) {}
};

struct crewnode {
    crew payload; crewnode* following;
    crewnode() : following(nullptr) {}
};

class registration {
private:
    flightnode* firstnode; flightnode* lastnode; int aircraftcount;
    crewnode* firstcrew; crewnode* lastcrew;
    int staffcount;
public:
    flighthash flightlookup;
    registration() {
        firstnode = nullptr; lastnode = nullptr; firstcrew = nullptr; lastcrew = nullptr; aircraftcount = 0;
        staffcount = 0;
    }
    ~registration() { resetrecords(); }
    void resetrecords() {
        while (firstnode != nullptr) {
            flightnode* saved = firstnode; firstnode = firstnode->following; delete saved->payload; delete saved;
        }
        lastnode = nullptr; aircraftcount = 0;
        while (firstcrew != nullptr) {
            crewnode* saved = firstcrew; firstcrew = firstcrew->following; delete saved;
        }
        lastcrew = nullptr; staffcount = 0; flightlookup.resetstorage();
    }
    bool catalogaircraft(flight* payload) {

        if (flightlookup.locate(payload->flightcode) != nullptr) {
            cout << "Error / callsign " << payload->flightcode << " already exists.\n";
            return false;
        }
        flightnode* treenode = new flightnode;
        treenode->payload = payload;
        treenode->following = nullptr;
        if (firstnode == nullptr) {
            firstnode = treenode; lastnode = treenode;
        }
        else {
            lastnode->following = treenode; lastnode = treenode;
        }
        aircraftcount++; flightlookup.storeentry(payload->flightcode, payload);
        return true;
    }
    flight* withdrawflight(word flightcode) {
        flightnode* prior = nullptr; flightnode* cursor = firstnode;
        while (cursor != nullptr && cursor->payload->flightcode != flightcode) {
            prior = cursor;cursor = cursor->following;
        }
        if (cursor == nullptr) return nullptr;

        if (prior == nullptr)
            firstnode = cursor->following;
        else

            prior->following = cursor->following;

        if (cursor == lastnode) lastnode = prior;
        flight* payload = cursor->payload; delete cursor; aircraftcount--; flightlookup.discardentry(flightcode);
        return payload;
    }
    void refreshflightlist() {
        flightnode* cursor = firstnode;
        while (cursor != nullptr) {
            cursor->payload->fuelremaining--; cursor = cursor->following;
        }
    }
    void printflightroster() {
        cout << "\n FLIGHT REGISTRY\n";
        if (firstnode == nullptr) {
            cout << "No active flights.\n";
            return;
        }
        cout << formatcolumn("Callsign", 9) << formatcolumn("Type", 16) << formatcolumn("Airline", 10) << formatcolumn("Pax", 5)
            << formatcolumn("Fuel", 5) << formatcolumn("Sector", 22) << formatcolumn("Runway", 10)
            << formatcolumn("Priority", 11) << "Pilot\n";
        flightnode* cursor = firstnode;
        while (cursor != nullptr) {
            flight* aircraft = cursor->payload;
            cout << formatcolumn(aircraft->flightcode, 9) << formatcolumn(aircraft->aircrafttype, 16) << formatcolumn(aircraft->carrier, 10)
                << formatcolumn(formatinteger(aircraft->occupants), 5) << formatcolumn(formatinteger(aircraft->fuelremaining), 5)
                << formatcolumn(aircraft->zone, 22) << formatcolumn(aircraft->landingstrip, 10)
                << formatcolumn(formatinteger(aircraft->urgency) + "-" + urgencylabel(aircraft->urgency), 11) << aircraft->captain << "\n";
            cursor = cursor->following;
        }
        cout << "Total active flights: " << aircraftcount << "\n";
    }
    void recordstaff(crew payload) {
        crewnode* treenode = new crewnode; treenode->payload = payload; treenode->following = nullptr;
        if (firstcrew == nullptr) {
            firstcrew = treenode; lastcrew = treenode;
        }
        else {
            lastcrew->following = treenode; lastcrew = treenode;
        }
        staffcount++;
    }
    void printstaffroster() {
        cout << "\n CREW MEMBERS\n";
        if (firstcrew == nullptr) {
            cout << "No crew records.\n";
            return;
        }
        cout << formatcolumn("ID", 8) << formatcolumn("Name", 26) << formatcolumn("Role", 12) << "Callsign\n";
        crewnode* cursor = firstcrew;
        while (cursor != nullptr) {
            cout << formatcolumn(cursor->payload.identifier, 8) << formatcolumn(cursor->payload.label, 26)
                << formatcolumn(cursor->payload.duty, 12) << cursor->payload.assignedflight << "\n";
            cursor = cursor->following;
        }
        cout << "Total crew: " << staffcount << "\n";
    }
    void printassignedcrew(word flightcode) {
        crewnode* cursor = firstcrew; bool matched = false;
        while (cursor != nullptr) {
            if (cursor->payload.assignedflight == flightcode) {
                cout << "   " << cursor->payload.duty << ": " << cursor->payload.label << " (" << cursor->payload.identifier
                    << ")\n";
                matched = true;
            }
            cursor = cursor->following;
        }
        if (!matched) cout << "   No crew assigned.\n";
    }
    bool hasstaff(word identifier) {
        crewnode* cursor = firstcrew;
        while (cursor != nullptr) {
            if (cursor->payload.identifier == identifier) return true;
            cursor = cursor->following;
        }
        return false;
    }
    word pickcaptain() {
        int captains = 0; crewnode* cursor = firstcrew;
        while (cursor != nullptr) {
            if (cursor->payload.duty == "Pilot") captains++;
            cursor = cursor->following;
        }
        if (captains == 0) return "Unknown Pilot";
        int candidate = rand() % captains; cursor = firstcrew;
        while (cursor != nullptr) {
            if (cursor->payload.duty == "Pilot") {
                if (candidate == 0) return cursor->payload.label;
                candidate--;
            }
            cursor = cursor->following;
        }
        return "Unknown Pilot";
    }
    flightnode* firstflight() { return firstnode; }
    int countaircraft() { return aircraftcount; }
};

// Module 2: LANDING & EMERGENCY DISPATCH

struct queuenode {
    flight* payload; queuenode* following;
    queuenode() : payload(nullptr), following(nullptr) {}
};

class emergencylanding {
private:
    queuenode* firstarrival; queuenode* lastarrival; int queuedcount; flight** priorityheap; int heapcount, heaplimit;
    bool precedes(flight* leftoperand, flight* rightoperand) {
        if (leftoperand->urgency != rightoperand->urgency) return leftoperand->urgency < rightoperand->urgency;
        return leftoperand->arrivaltick < rightoperand->arrivaltick;
    }
    void exchangeentries(int indexer, int offsetter) {

        flight* saved = priorityheap[indexer]; priorityheap[indexer] = priorityheap[offsetter]; priorityheap[offsetter] = saved;
    }
    void sifthigher(int slotindex) {
        while (slotindex > 0) {
            int predecessor = (slotindex - 1) / 2;
            if (precedes(priorityheap[slotindex], priorityheap[predecessor])) {
                exchangeentries(slotindex, predecessor); slotindex = predecessor;
            }
            else
                break;
        }
    }
    void siftlower(int slotindex) {
        while (true) {
            int leftbranch = 2 * slotindex + 1,
                rightbranch = 2 * slotindex + 2,
                minimum = slotindex;
            if (leftbranch < heapcount && precedes(priorityheap[leftbranch], priorityheap[minimum]))
                minimum = leftbranch;
            if (rightbranch < heapcount && precedes(priorityheap[rightbranch], priorityheap[minimum]))
                minimum = rightbranch;

            if (minimum == slotindex) break;
            exchangeentries(slotindex, minimum); slotindex = minimum;
        }
    }
    void expandheap() {
        int expandedcapacity = heaplimit * 2; flight** larger = new flight * [expandedcapacity];
        for (int indexer = 0; indexer < heapcount; indexer++) larger[indexer] = priorityheap[indexer];
        delete[] priorityheap; priorityheap = larger; heaplimit = expandedcapacity;
    }
public:
    emergencylanding() {
        firstarrival = nullptr; lastarrival = nullptr; queuedcount = 0; heaplimit = 10; heapcount = 0;
        priorityheap = new flight * [heaplimit];
    }
    ~emergencylanding() {
        resetrecords(); delete[] priorityheap;
    }
    void resetrecords() {
        while (!hasnonormalarrivals()) takenormalarrival();
        heapcount = 0;
    }
    void queuenormalarrival(flight* payload) {
        queuenode* treenode = new queuenode; treenode->payload = payload; treenode->following = nullptr;
        if (lastarrival == nullptr) {
            firstarrival = treenode; lastarrival = treenode;
        }
        else {
            lastarrival->following = treenode; lastarrival = treenode;
        }
        queuedcount++;
    }
    flight* takenormalarrival() {
        if (firstarrival == nullptr) return nullptr;
        queuenode* saved = firstarrival; flight* payload = saved->payload; firstarrival = firstarrival->following;
        if (firstarrival == nullptr) lastarrival = nullptr;
        delete saved; queuedcount--;
        return payload;
    }
    flight* firstnormalarrival() {
        if (firstarrival == nullptr) return nullptr;
        return firstarrival->payload;
    }
    bool hasnonormalarrivals() { return firstarrival == nullptr; }
    void printnormalarrivals() {
        cout << "\n Normal Landing Queue (FIFO)\n";
        if (firstarrival == nullptr) {
            cout << "Queue is empty.\n";
            return;
        }
        queuenode* cursor = firstarrival; int queueposition = 1;
        while (cursor != nullptr) {
            cout << queueposition << ". " << formatcolumn(cursor->payload->flightcode, 9) << " fuel " << cursor->payload->fuelremaining
                << "  at " << cursor->payload->zone << "  > " << cursor->payload->landingstrip << "\n";
            cursor = cursor->following; queueposition++;
        }
    }
    void queueurgentarrival(flight* payload) {
        if (heapcount == heaplimit) expandheap();
        priorityheap[heapcount] = payload; heapcount++; sifthigher(heapcount - 1);
    }
    flight* takeurgentarrival() {
        if (heapcount == 0) return nullptr;
        flight* stackhead = priorityheap[0]; priorityheap[0] = priorityheap[heapcount - 1]; heapcount--;
        if (heapcount > 0) siftlower(0);
        return stackhead;
    }
    flight* nexturgentarrival() {
        if (heapcount == 0) return nullptr;
        return priorityheap[0];
    }
    bool hasnourgentarrivals() { return heapcount == 0; }
    void printurgentarrivals() {
        cout << "\n Emergency Heap (most urgent first in array index 0)\n";
        if (heapcount == 0) {
            cout << "No pending emergencies.\n";
            return;
        }
        for (int indexer = 0; indexer < heapcount; indexer++) {
            cout << "[" << indexer << "] " << formatcolumn(priorityheap[indexer]->flightcode, 9)
                << formatcolumn(urgencylabel(priorityheap[indexer]->urgency), 11) << " arrived tick " << priorityheap[indexer]->arrivaltick
                << "  at " << priorityheap[indexer]->zone << "\n";
        }
        cout << "Next emergency (peekMin): " << priorityheap[0]->flightcode << "\n";
    }
    int counturgentarrivals() { return heapcount; }
    int countnormalarrivals() { return queuedcount; }
    void schedulearrival(flight* payload) {

        if (payload->urgency == 9)
            queuenormalarrival(payload);
        else
            queueurgentarrival(payload);
    }
    flight* takepriorityarrival() {
        if (!hasnonormalarrivals()) return takenormalarrival();
        return takeurgentarrival();
    }
    void withdrawflight(word flightcode)

    {

        queuenode* prior = nullptr; queuenode* cursor = firstarrival;
        while (cursor != nullptr) {
            if (cursor->payload->flightcode == flightcode) {
                if (prior == nullptr)
                    firstarrival = cursor->following;
                else
                    prior->following = cursor->following;
                if (cursor == lastarrival) lastarrival = prior;
                delete cursor; queuedcount--;
                break;
            }
            prior = cursor; cursor = cursor->following;
        }

        for (int indexer = 0; indexer < heapcount; indexer++) {
            if (priorityheap[indexer]->flightcode == flightcode) {
                priorityheap[indexer] = priorityheap[heapcount - 1]; heapcount--;
                if (indexer < heapcount) {
                    siftlower(indexer); sifthigher(indexer);
                }
                break;
            }
        }
    }
};

// Module 3: COMMAND HISTORY & UNDO

struct commandnode {
    int clocktick; word instruction, flightcode; commandnode* preceding; commandnode* following;
    commandnode() : clocktick(0), preceding(nullptr), following(nullptr) {}
};

struct snapshot {
    word operation, flightcode, landingstrip, zone, condition; int urgency, alarmtick, timewindow; bool blockedlink;
    int reputationdelta, handleddelta;
    snapshot() : urgency(9), alarmtick(0), timewindow(8), blockedlink(false), reputationdelta(0), handleddelta(0) {}
};

struct stacknode {
    snapshot payload; stacknode* following;
    stacknode() : following(nullptr) {}
};

class commandhistory {
private:
    commandnode* firstnode; commandnode* lastnode; int operationcount; stacknode* stackhead;
public:
    commandhistory() {
        firstnode = nullptr; lastnode = nullptr; stackhead = nullptr; operationcount = 0;
    }
    ~commandhistory() { resetrecords(); }
    void resetrecords() {
        while (firstnode != nullptr) {
            commandnode* saved = firstnode; firstnode = firstnode->following; delete saved;
        }
        lastnode = nullptr; operationcount = 0; resetrecovery();
    }
    void resetrecovery() {
        while (stackhead != nullptr) {
            stacknode* saved = stackhead; stackhead = stackhead->following; delete saved;
        }
    }
    void recordcommand(int clocktick, word instruction, word flightcode) {
        commandnode* treenode = new commandnode; treenode->clocktick = clocktick; treenode->instruction = instruction;
        treenode->flightcode = flightcode; treenode->following = nullptr; treenode->preceding = lastnode;
        if (lastnode == nullptr)
            firstnode = treenode;
        else
            lastnode->following = treenode;
        lastnode = treenode; operationcount++;
    }
    void recordrecovery(flight* payload, word operation, int reputationdelta, int handleddelta) {
        stacknode* treenode = new stacknode; treenode->payload.operation = operation; treenode->payload.flightcode = payload->flightcode;
        treenode->payload.landingstrip = payload->landingstrip; treenode->payload.zone = payload->zone; treenode->payload.condition = payload->condition;
        treenode->payload.urgency = payload->urgency; treenode->payload.alarmtick = payload->alarmtick;
        treenode->payload.timewindow = payload->timewindow; treenode->payload.blockedlink = payload->blockedlink;
        treenode->payload.reputationdelta = reputationdelta; treenode->payload.handleddelta = handleddelta;
        treenode->following = stackhead; stackhead = treenode;
    }
    bool restoresnapshot(flighthash& buckets, snapshot& recovery) {
        if (stackhead == nullptr) return false;
        stacknode* saved = stackhead; stackhead = stackhead->following; recovery = saved->payload; delete saved;
        flight* payload = buckets.locate(recovery.flightcode);
        if (payload == nullptr) return false;
        payload->landingstrip = recovery.landingstrip; payload->zone = recovery.zone; payload->condition = recovery.condition;
        payload->urgency = recovery.urgency; payload->alarmtick = recovery.alarmtick;
        payload->timewindow = recovery.timewindow;
        return true;
    }
    void printcommandlog(int tally) {
        cout << "\n Last " << tally << " Commands (newest first)\n";
        if (lastnode == nullptr) {
            cout << "No commands yet.\n";
            return;
        }
        commandnode* cursor = lastnode; int printed = 0;
        while (cursor != nullptr && printed < tally) {
            cout << "Tick-" << formatcolumn(formatinteger(cursor->clocktick), 3) << " " << formatcolumn(cursor->instruction, 26)
                << cursor->flightcode << "\n";
            cursor = cursor->preceding; printed++;
        }
    }
    void printlatestcommand() {
        if (lastnode == nullptr)
            cout << "No commands yet.\n";
        else
            cout << "Last command: Tick-" << lastnode->clocktick << " " << lastnode->instruction << " " << lastnode->flightcode
            << "\n";
    }
    bool hasrecovery() { return stackhead != nullptr; }
};

// Module 4 & 5: FLIGHT MANIFEST & INDEX

class flightindex {
    struct treenode {
        flight* payload; treenode* leftbranch, * rightbranch; int nodeheight;
        treenode(flight* aircraft) : payload(aircraft), leftbranch(0), rightbranch(0), nodeheight(1) {}
    }; treenode* treeroot; bool selfbalancing;
    int subtreeheight(treenode* entry) { return entry ? entry->nodeheight : 0; }
    void refreshheight(treenode* entry) {
        int leftoperand = subtreeheight(entry->leftbranch), rightoperand = subtreeheight(entry->rightbranch); entry->nodeheight = 1 + (leftoperand > rightoperand ? leftoperand : rightoperand);
    }
    treenode* rotateleft(treenode* entry) {
        treenode* frontier = entry->rightbranch; entry->rightbranch = frontier->leftbranch; frontier->leftbranch = entry; refreshheight(entry); refreshheight(frontier);
        return frontier;
    }
    treenode* rotateright(treenode* entry) {
        treenode* frontier = entry->leftbranch; entry->leftbranch = frontier->rightbranch; frontier->rightbranch = entry; refreshheight(entry); refreshheight(frontier);
        return frontier;
    }
    treenode* rebalancetree(treenode* entry) {
        if (!entry) return entry;
        refreshheight(entry);
        if (!selfbalancing) return entry;
        int divisor = subtreeheight(entry->leftbranch) - subtreeheight(entry->rightbranch);
        if (divisor > 1) {
            if (subtreeheight(entry->leftbranch->leftbranch) < subtreeheight(entry->leftbranch->rightbranch)) entry->leftbranch = rotateleft(entry->leftbranch);
            return rotateright(entry);
        }
        if (divisor < -1) {
            if (subtreeheight(entry->rightbranch->rightbranch) < subtreeheight(entry->rightbranch->leftbranch)) entry->rightbranch = rotateright(entry->rightbranch);
            return rotateleft(entry);
        }
        return entry;
    }
    treenode* storeentry(treenode* entry, flight* aircraft) {
        if (!entry) return new treenode(aircraft);
        if (aircraft->flightcode < entry->payload->flightcode)
            entry->leftbranch = storeentry(entry->leftbranch, aircraft);
        else if (aircraft->flightcode > entry->payload->flightcode)
            entry->rightbranch = storeentry(entry->rightbranch, aircraft);
        return rebalancetree(entry);
    }
    treenode* excisefrom(treenode* entry, word assignedflight) {
        if (!entry) return 0;
        if (assignedflight < entry->payload->flightcode)
            entry->leftbranch = excisefrom(entry->leftbranch, assignedflight);
        else if (assignedflight > entry->payload->flightcode)
            entry->rightbranch = excisefrom(entry->rightbranch, assignedflight);
        else {
            if (!entry->leftbranch || !entry->rightbranch) {
                treenode* frontier = entry->leftbranch ? entry->leftbranch : entry->rightbranch; delete entry;
                return frontier;
            }
            treenode* frontier = entry->rightbranch;
            while (frontier->leftbranch) frontier = frontier->leftbranch;
            entry->payload = frontier->payload; entry->rightbranch = excisefrom(entry->rightbranch, frontier->payload->flightcode);
        }
        return rebalancetree(entry);
    }
    void deletetreenodes(treenode* entry) {
        if (!entry) return;
        deletetreenodes(entry->leftbranch); deletetreenodes(entry->rightbranch); delete entry;
    }
    void printsubtree(treenode* entry) {
        if (!entry) return;
        printsubtree(entry->leftbranch);
        cout << entry->payload->flightcode << " | " << entry->payload->aircrafttype << " | " << entry->payload->zone << " | "
            << urgencylabel(entry->payload->urgency) << '\n';
        printsubtree(entry->rightbranch);
    }
    void collectprefixmatches(treenode* entry, word lookupkey, int& matchcount) {
        if (!entry) return;
        collectprefixmatches(entry->leftbranch, lookupkey, matchcount);
        if (hasprefix(entry->payload->flightcode, lookupkey)) {
            cout << entry->payload->flightcode << '\n'; matchcount++;
        }
        collectprefixmatches(entry->rightbranch, lookupkey, matchcount);
    }
public:
    flightindex(bool balancedindex) : treeroot(0), selfbalancing(balancedindex) {}
    ~flightindex() { deletetreenodes(treeroot); }
    void storeentry(flight* aircraft) { treeroot = storeentry(treeroot, aircraft); }
    void discardentry(word assignedflight) { treeroot = excisefrom(treeroot, assignedflight); }
    flight* lookupflight(word assignedflight) {
        treenode* entry = treeroot;
        while (entry) {
            if (assignedflight == entry->payload->flightcode) return entry->payload;
            entry = assignedflight < entry->payload->flightcode ? entry->leftbranch : entry->rightbranch;
        }
        return 0;
    }
    int indexheight() { return subtreeheight(treeroot); }
    void resetindex() {
        deletetreenodes(treeroot); treeroot = 0;
    }
    void printorderedflights() {
        cout << (selfbalancing ? "AVL index\n" : "BST manifest\n"); printsubtree(treeroot);
    }
    void printprefixmatches(word lookupkey) {
        int matchcount = 0; collectprefixmatches(treeroot, lookupkey, matchcount);
        if (!matchcount) cout << "none\n";
    }
};

class bstflight : public flightindex { 
public:
    bstflight() : flightindex(false) {}
};

class avlflight : public flightindex { 
public:
    avlflight() : flightindex(true) {}
};

// Module 6: AIRSPACE NETWORK 

struct edgenode { 
    int arrivalzone, corridortime; edgenode* following;
};

class spacegraph { 
private:
    int room, zonecount; word* sectorlabels; bool* stripflags, * emergencyflags; edgenode** connections;
    int** weightmatrix;
    void unlinkneighbor(int departure, int arrivalzone) {
        edgenode* prior = nullptr; edgenode* cursor = connections[departure];
        while (cursor != nullptr) {
            if (cursor->arrivalzone == arrivalzone) {
                if (prior == nullptr)
                    connections[departure] = cursor->following;
                else
                    prior->following = cursor->following;
                delete cursor;
                return;
            }
            prior = cursor; cursor = cursor->following;
        }
    }

    void linkneighbor(int departure, int arrivalzone, int corridortime) {
        edgenode* treenode = new edgenode; treenode->arrivalzone = arrivalzone; treenode->corridortime = corridortime; treenode->following = connections[departure];
        connections[departure] = treenode;
    }
public:

    spacegraph(int sectorcapacity = 30) {
        room = sectorcapacity; zonecount = 0; sectorlabels = new word[room]; stripflags = new bool[room];
        emergencyflags = new bool[room]; connections = new edgenode * [room];
        weightmatrix = new int* [room];
        for (int indexer = 0; indexer < room; indexer++) {
            connections[indexer] = nullptr; stripflags[indexer] = false; emergencyflags[indexer] = false;
            weightmatrix[indexer] = new int[room];
            for (int offsetter = 0; offsetter < room; offsetter++) weightmatrix[indexer][offsetter] = 0;
        }
    }
    ~spacegraph() {
        resetstorage();
        for (int indexer = 0; indexer < room; indexer++) delete[] weightmatrix[indexer];
        delete[] weightmatrix; delete[] connections; delete[] sectorlabels; delete[] stripflags; delete[] emergencyflags;
    }

    void resetstorage() {
        for (int indexer = 0; indexer < room; indexer++) {
            while (connections[indexer] != nullptr) {
                edgenode* saved = connections[indexer]; connections[indexer] = connections[indexer]->following; delete saved;
            }
            for (int offsetter = 0; offsetter < room; offsetter++) weightmatrix[indexer][offsetter] = 0;
            stripflags[indexer] = false; emergencyflags[indexer] = false; sectorlabels[indexer] = "";
        }
        zonecount = 0;
    }

    int createzone(word label, bool landingstrip = false, bool urgent = false) {
        int registered = lookupzone(label);
        if (registered != -1) return registered;
        if (zonecount == room) {
            cout << "Error / airspace is full, cannot add " << label << "\n";
            return -1;
        }
        sectorlabels[zonecount] = label; stripflags[zonecount] = landingstrip; emergencyflags[zonecount] = urgent;
        zonecount++;
        return zonecount - 1;
    }

    int lookupzone(word label) {
        for (int indexer = 0; indexer < zonecount; indexer++)
            if (uppercasetext(sectorlabels[indexer]) == uppercasetext(label)) return indexer;
        return -1;
    }

    bool connectzones(int departure, int arrivalzone, int corridorseconds) {
        if (departure < 0 || arrivalzone < 0 || departure >= zonecount || arrivalzone >= zonecount || departure == arrivalzone ||
            corridorseconds <= 0)
            return false;
        if (weightmatrix[departure][arrivalzone] != 0)

            return false;
        weightmatrix[departure][arrivalzone] = corridorseconds; weightmatrix[arrivalzone][departure] = corridorseconds;
        linkneighbor(departure, arrivalzone, corridorseconds); linkneighbor(arrivalzone, departure, corridorseconds);
        return true;
    }

    bool connectzones(word departure, word arrivalzone, int corridorseconds) {
        return connectzones(lookupzone(departure), lookupzone(arrivalzone), corridorseconds);
    }
    bool disconnectzones(int departure, int arrivalzone) {
        if (departure < 0 || arrivalzone < 0 || departure >= zonecount || arrivalzone >= zonecount) return false;
        if (weightmatrix[departure][arrivalzone] == 0) return false;
        weightmatrix[departure][arrivalzone] = 0; weightmatrix[arrivalzone][departure] = 0; unlinkneighbor(departure, arrivalzone); unlinkneighbor(arrivalzone, departure);
        return true;
    }
    int corridorcost(int departure, int arrivalzone) {
        if (departure < 0 || arrivalzone < 0 || departure >= zonecount || arrivalzone >= zonecount) return 0;
        return weightmatrix[departure][arrivalzone];
    }
    void printconnections() {
        cout << "\n Airspace Adjacency List (weight in seconds)\n";
        for (int indexer = 0; indexer < zonecount; indexer++) {
            cout << formatcolumn(sectorlabels[indexer], 22) << ": "; edgenode* cursor = connections[indexer];
            if (cursor == nullptr) cout << "(no corridors)";
            while (cursor != nullptr) {
                cout << sectorlabels[cursor->arrivalzone] << "(" << cursor->corridortime << "s)";
                if (cursor->following != nullptr) cout << ", ";
                cursor = cursor->following;
            }
            cout << "\n";
        }
    }

    void printweightmatrix() {
        cout << "\n Airspace Adjacency Matrix (seconds, 0 = no corridor)\n"; cout << formatcolumn("", 5);
        for (int offsetter = 0; offsetter < zonecount; offsetter++) cout << formatcolumn("[" + formatinteger(offsetter) + "]", 5);
        cout << "\n";
        for (int indexer = 0; indexer < zonecount; indexer++) {
            cout << formatcolumn("[" + formatinteger(indexer) + "]", 5);
            for (int offsetter = 0; offsetter < zonecount; offsetter++) cout << formatcolumn(formatinteger(weightmatrix[indexer][offsetter]), 5);
            cout << "\n";
        }
        cout << "Legend: ";
        for (int indexer = 0; indexer < zonecount; indexer++) cout << "[" << indexer << "] " << sectorlabels[indexer] << "  ";
        cout << "\n";
    }
    void printzonechoices(bool stripsonly) {
        for (int indexer = 0; indexer < zonecount; indexer++) {
            if (stripsonly && !stripflags[indexer]) continue;
            cout << "  [" << indexer << "] " << sectorlabels[indexer];
            if (stripflags[indexer] && emergencyflags[indexer]) cout << " (emergency-capable)";
            cout << "\n";
        }
    }
    int countzones() { return zonecount; }
    word zonename(int slotindex) {
        if (slotindex < 0 || slotindex >= zonecount) return "";
        return sectorlabels[slotindex];
    }
    bool islandingstrip(int slotindex) { return slotindex >= 0 && slotindex < zonecount&& stripflags[slotindex]; }
    bool supportsemergencies(word label) {
        int slotindex = lookupzone(label);
        return slotindex != -1 && stripflags[slotindex] && emergencyflags[slotindex];
    }
    edgenode* neighborlist(int slotindex) { return connections[slotindex]; }
};

// Module 7: RADAR SWEEP

class intqueue {
private:
    int* elements, room, readindex, tally;
public:
    intqueue(int entrycount) {
        room = entrycount; elements = new int[room]; readindex = 0; tally = 0;
    }
    ~intqueue() { delete[] elements; }
    bool putback(int quantity) {
        if (tally == room) return false;
        elements[(readindex + tally) % room] = quantity; tally++;
        return true;
    }
    int takefront() {
        int quantity = elements[readindex]; readindex = (readindex + 1) % room; tally--;
        return quantity;
    }
    bool hasnoentries() { return tally == 0; }
};

struct intstacknode {
    int quantity; intstacknode* following;
};

class intstack {
private:
    intstacknode* stackhead;
public:
    intstack() { stackhead = nullptr; }
    ~intstack() {
        while (!hasnoentries()) takeitem();
    }
    void putitem(int quantity) {
        intstacknode* treenode = new intstacknode; treenode->quantity = quantity; treenode->following = stackhead; stackhead = treenode;
    }
    int takeitem() {
        intstacknode* saved = stackhead; int quantity = saved->quantity; stackhead = stackhead->following; delete saved;
        return quantity;
    }
    bool hasnoentries() { return stackhead == nullptr; }
};

class radarsweep {
private:
    spacegraph* sectorgraph;
public:
    radarsweep(spacegraph* network) { sectorgraph = network; }
    int sweepbreadthfirst(int startingzone) {
        int overallcount = sectorgraph->countzones();
        if (startingzone < 0 || startingzone >= overallcount) {
            cout << "Error / invalid source sector.\n";
            return 0;
        }
        bool* seen = new bool[overallcount]; int* hopdepth = new int[overallcount];
        for (int indexer = 0; indexer < overallcount; indexer++) {
            seen[indexer] = false; hopdepth[indexer] = -1;
        }
        intqueue recordline(overallcount); recordline.putback(startingzone); seen[startingzone] = true; hopdepth[startingzone] = 0;
        int seencount = 0, shownlevel = -1;
        cout << "\nBFS Radar Sweep from " << sectorgraph->zonename(startingzone) << ":\n";
        while (!recordline.hasnoentries()) {
            int zone = recordline.takefront(); seencount++;
            if (hopdepth[zone] != shownlevel) {
                shownlevel = hopdepth[zone]; cout << "\n  Level " << shownlevel << ": ";
            }
            cout << sectorgraph->zonename(zone) << "   "; edgenode* corridor = sectorgraph->neighborlist(zone);
            while (corridor != nullptr) {
                if (!seen[corridor->arrivalzone]) {
                    seen[corridor->arrivalzone] = true; hopdepth[corridor->arrivalzone] = hopdepth[zone] + 1; recordline.putback(corridor->arrivalzone);
                }
                corridor = corridor->following;
            }
        }
        cout << "\nSectors visited: " << seencount << " of " << overallcount << "\n"; delete[] seen;
        delete[] hopdepth;
        return seencount;
    }
    void printnearbyzones(int startingzone, int hoplimit) {
        int overallcount = sectorgraph->countzones();
        if (startingzone < 0 || startingzone >= overallcount) return;
        int* hopdepth = new int[overallcount];
        for (int indexer = 0; indexer < overallcount; indexer++) hopdepth[indexer] = -1;
        intqueue recordline(overallcount); recordline.putback(startingzone); hopdepth[startingzone] = 0;
        cout << "Sectors within " << hoplimit << " hops of " << sectorgraph->zonename(startingzone) << ": ";
        while (!recordline.hasnoentries()) {
            int zone = recordline.takefront();
            if (zone != startingzone) cout << sectorgraph->zonename(zone) << "(" << hopdepth[zone] << ")  ";
            if (hopdepth[zone] == hoplimit) continue;
            edgenode* corridor = sectorgraph->neighborlist(zone);
            while (corridor != nullptr) {
                if (hopdepth[corridor->arrivalzone] == -1) {
                    hopdepth[corridor->arrivalzone] = hopdepth[zone] + 1; recordline.putback(corridor->arrivalzone);
                }
                corridor = corridor->following;
            }
        }
        cout << "\n"; delete[] hopdepth;
    }
    void sweepdepthfirst(int startingzone) {
        int overallcount = sectorgraph->countzones();
        if (startingzone < 0 || startingzone >= overallcount) {
            cout << "Error / invalid source sector.\n";
            return;
        }
        bool* seen = new bool[overallcount];
        for (int indexer = 0; indexer < overallcount; indexer++) seen[indexer] = false;
        intstack workstack; workstack.putitem(startingzone);
        cout << "\nDFS Sector Traversal from " << sectorgraph->zonename(startingzone) << ":\n  "; int visitorder = 1;
        while (!workstack.hasnoentries()) {
            int zone = workstack.takeitem();
            if (seen[zone]) continue;
            seen[zone] = true; cout << visitorder << "." << sectorgraph->zonename(zone) << "  "; visitorder++;
            edgenode* corridor = sectorgraph->neighborlist(zone);
            while (corridor != nullptr) {
                if (!seen[corridor->arrivalzone]) workstack.putitem(corridor->arrivalzone);
                corridor = corridor->following;
            }
        }
        cout << "\n"; delete[] seen;
    }
    bool canreachzone(int departure, int arrivalzone) {
        int overallcount = sectorgraph->countzones();
        if (departure < 0 || arrivalzone < 0 || departure >= overallcount || arrivalzone >= overallcount) return false;
        bool* seen = new bool[overallcount];
        for (int indexer = 0; indexer < overallcount; indexer++) seen[indexer] = false;
        intstack workstack; workstack.putitem(departure); bool matchcount = false;
        while (!workstack.hasnoentries() && !matchcount) {
            int zone = workstack.takeitem();
            if (zone == arrivalzone) matchcount = true;
            if (seen[zone]) continue;
            seen[zone] = true; edgenode* corridor = sectorgraph->neighborlist(zone);
            while (corridor != nullptr) {
                if (!seen[corridor->arrivalzone]) workstack.putitem(corridor->arrivalzone);
                corridor = corridor->following;
            }
        }
        delete[] seen;
        return matchcount;
    }
    bool canreachzone(word departure, word arrivalzone) {
        return canreachzone(sectorgraph->lookupzone(departure), sectorgraph->lookupzone(arrivalzone));
    }
    bool runmissingsearch(word reportedsector) {
        int overallcount = sectorgraph->countzones(); int beginindex = sectorgraph->lookupzone("Control Tower");
        int destinationzone = sectorgraph->lookupzone(reportedsector);
        if (beginindex == -1 || destinationzone == -1) {
            cout << "Radar: sector \"" << reportedsector << "\" does not exist.\n";
            return false;
        }
        bool* seen = new bool[overallcount]; int* predecessor = new int[overallcount];
        for (int indexer = 0; indexer < overallcount; indexer++) {
            seen[indexer] = false; predecessor[indexer] = -1;
        }
        intqueue recordline(overallcount); recordline.putback(beginindex); seen[beginindex] = true; bool matchcount = false;
        while (!recordline.hasnoentries() && !matchcount) {
            int zone = recordline.takefront();
            if (zone == destinationzone) {
                matchcount = true;
                break;
            }
            edgenode* corridor = sectorgraph->neighborlist(zone);
            while (corridor != nullptr) {
                if (!seen[corridor->arrivalzone]) {
                    seen[corridor->arrivalzone] = true; predecessor[corridor->arrivalzone] = zone; recordline.putback(corridor->arrivalzone);
                }
                corridor = corridor->following;
            }
        }
        if (matchcount) {
            int* itinerary = new int[overallcount], pathlength = 0, cursor = destinationzone;
            while (cursor != -1) {
                itinerary[pathlength] = cursor; pathlength++; cursor = predecessor[cursor];
            }
            cout << "Radar path: ";
            for (int indexer = pathlength - 1; indexer >= 0; indexer--) {
                cout << sectorgraph->zonename(itinerary[indexer]);
                if (indexer > 0) cout << " > ";
            }
            cout << "\n"; delete[] itinerary;
        }
        delete[] seen; delete[] predecessor;
        return matchcount;
    }
};

// Module 8: FASTEST INTERCEPT ROUTE

const int routecapacity = 50;
const int unreachableduration = 1000000000;

struct route {
    int itinerary[routecapacity], pathlength, totalduration;
    route() : itinerary(), pathlength(0), totalduration(-1) {}
};

struct heapitem {
    int sectorindex, traveltime;
};

class distanceheap {
private:
    heapitem* elements; int entrycount, room;
    void exchangeentries(int indexer, int offsetter) {
        heapitem saved = elements[indexer]; elements[indexer] = elements[offsetter]; elements[offsetter] = saved;
    }
public:
    distanceheap(int entrylimit) {
        room = entrylimit; elements = new heapitem[room]; entrycount = 0;
    }
    ~distanceheap() { delete[] elements; }
    void putitem(int sectorindex, int traveltime) {
        if (entrycount == room) {
            heapitem* larger = new heapitem[room * 2];
            for (int indexer = 0; indexer < entrycount; indexer++) larger[indexer] = elements[indexer];
            delete[] elements; elements = larger; room = room * 2;
        }
        elements[entrycount].sectorindex = sectorindex; elements[entrycount].traveltime = traveltime; int slotindex = entrycount; entrycount++;
        while (slotindex > 0 && elements[(slotindex - 1) / 2].traveltime > elements[slotindex].traveltime) {
            exchangeentries(slotindex, (slotindex - 1) / 2); slotindex = (slotindex - 1) / 2;
        }
    }
    heapitem takeitem() {
        heapitem stackhead = elements[0]; entrycount--; elements[0] = elements[entrycount]; int slotindex = 0;
        while (true) {
            int leftbranch = 2 * slotindex + 1, rightbranch = 2 * slotindex + 2, minimum = slotindex;
            if (leftbranch < entrycount && elements[leftbranch].traveltime < elements[minimum].traveltime) minimum = leftbranch;
            if (rightbranch < entrycount && elements[rightbranch].traveltime < elements[minimum].traveltime) minimum = rightbranch;
            if (minimum == slotindex) break;
            exchangeentries(slotindex, minimum); slotindex = minimum;
        }
        return stackhead;
    }
    bool hasnoentries() { return entrycount == 0; }
};

class routefinder {
private:
    spacegraph* sectorgraph;
public:
    routefinder(spacegraph* network) { sectorgraph = network; }
    route planrunwayroute(int startingzone, int arrivalcity) {
        route outcome; outcome.pathlength = 0; outcome.totalduration = -1; int overallcount = sectorgraph->countzones();
        if (startingzone < 0 || arrivalcity < 0 || startingzone >= overallcount || arrivalcity >= overallcount) return outcome;
        int* traveltime = new int[overallcount], * predecessor = new int[overallcount]; bool* processed = new bool[overallcount];
        for (int indexer = 0; indexer < overallcount; indexer++) {
            traveltime[indexer] = unreachableduration; predecessor[indexer] = -1; processed[indexer] = false;
        }
        traveltime[startingzone] = 0; distanceheap pendingroutes(overallcount * 2); pendingroutes.putitem(startingzone, 0);
        while (!pendingroutes.hasnoentries()) {
            heapitem element = pendingroutes.takeitem(); int fromvertex = element.sectorindex;
            if (processed[fromvertex]) continue;
            processed[fromvertex] = true;
            if (fromvertex == arrivalcity) break;
            for (int tovertex = 0; tovertex < overallcount; tovertex++) {
                int corridortime = sectorgraph->corridorcost(fromvertex, tovertex);
                if (corridortime > 0 && !processed[tovertex] && traveltime[fromvertex] + corridortime < traveltime[tovertex]) {
                    traveltime[tovertex] = traveltime[fromvertex] + corridortime; predecessor[tovertex] = fromvertex; pendingroutes.putitem(tovertex, traveltime[tovertex]);
                }
            }
        }
        if (traveltime[arrivalcity] != unreachableduration) {
            int reversepath[routecapacity] = {}, tally = 0, cursor = arrivalcity;
            while (cursor != -1 && tally < routecapacity) {
                reversepath[tally] = cursor; tally++; cursor = predecessor[cursor];
            }
            for (int indexer = 0; indexer < tally; indexer++) outcome.itinerary[indexer] = reversepath[tally - 1 - indexer];
            outcome.pathlength = tally; outcome.totalduration = traveltime[arrivalcity];
        }
        delete[] traveltime; delete[] predecessor; delete[] processed;
        return outcome;
    }
    route planrunwayroute(word startingzone, word arrivalcity) {
        return planrunwayroute(sectorgraph->lookupzone(startingzone), sectorgraph->lookupzone(arrivalcity));
    }
    void printitinerary(route itinerary) {
        if (itinerary.totalduration < 0) {
            cout << "No route exists (corridor disabled or sector unreachable). Go Around!\n";
            return;
        }
        cout << "Route: ";
        for (int indexer = 0; indexer < itinerary.pathlength; indexer++) {
            cout << sectorgraph->zonename(itinerary.itinerary[indexer]);
            if (indexer < itinerary.pathlength - 1) cout << " > ";
        }
        cout << "\nHops: " << itinerary.pathlength - 1 << "   Total travel time: " << itinerary.totalduration << " seconds ("
            << itinerary.totalduration / 30 << " ticks)\n";
    }
    word choosehop(word zone, word landingstrip) {
        route itinerary = planrunwayroute(zone, landingstrip);
        if (itinerary.totalduration <= 0 || itinerary.pathlength < 2) return "";
        return sectorgraph->zonename(itinerary.itinerary[1]);
    }
};

// Module 9: MINIMUM RADAR COVERAGE

struct mstedge {
    int departure, arrivalzone, corridortime;
};

class radarmst {
private:
    spacegraph* sectorgraph;
    mstedge* coverageedges;
    int coveragecount, totalduration, networksize;

    void releasebuffers() {
        if (coverageedges != nullptr)
            delete[] coverageedges;

        coverageedges = nullptr;
    }

public:

    radarmst(spacegraph* network) {
        sectorgraph = network;
        coverageedges = nullptr;
        coveragecount = 0;
        totalduration = 0;
        networksize = 0;
    }

    ~radarmst() {
        releasebuffers();
    }

    void buildspanningtree() {

        releasebuffers();

        networksize = sectorgraph->countzones();
        coveragecount = 0;
        totalduration = 0;

        if (networksize == 0)
            return;

        coverageedges = new mstedge[networksize];

        bool* seen = new bool[networksize];
        int* lookupkey = new int[networksize];
        int* predecessor = new int[networksize];

        for (int indexer = 0; indexer < networksize; indexer++) {
            seen[indexer] = false;
            lookupkey[indexer] = -1;
            predecessor[indexer] = -1;
        }

        lookupkey[0] = 0;

        for (int tally = 0; tally < networksize; tally++) {

            int minimum = -1;

            for (int indexer = 0; indexer < networksize; indexer++) {

                if (!seen[indexer] && lookupkey[indexer] != -1) {

                    if (minimum == -1 ||
                        lookupkey[indexer] < lookupkey[minimum]) {

                        minimum = indexer;
                    }
                }
            }

            if (minimum == -1) {

                for (int indexer = 0; indexer < networksize; indexer++) {
                    if (!seen[indexer]) {
                        minimum = indexer;
                        lookupkey[indexer] = 0;
                        break;
                    }
                }
            }

            if (minimum == -1)
                break;

            seen[minimum] = true;

            if (predecessor[minimum] != -1) {

                coverageedges[coveragecount].departure = predecessor[minimum];
                coverageedges[coveragecount].arrivalzone = minimum;
                coverageedges[coveragecount].corridortime = lookupkey[minimum];

                totalduration += lookupkey[minimum];
                coveragecount++;
            }

            for (int indexer = 0; indexer < networksize; indexer++) {

                int corridortime = sectorgraph->corridorcost(minimum, indexer);

                if (corridortime > 0 && !seen[indexer]) {

                    if (lookupkey[indexer] == -1 || corridortime < lookupkey[indexer]) {

                        lookupkey[indexer] = corridortime;
                        predecessor[indexer] = minimum;
                    }
                }
            }
        }

        delete[] seen;
        delete[] lookupkey;
        delete[] predecessor;
    }

    void printspanningtree() {

        cout << "\n Minimum Radar Coverage (Prim's MST)\n";

        if (coveragecount == 0) {
            cout << "MST is empty or contains no corridors.\n";
            return;
        }

        for (int indexer = 0; indexer < coveragecount; indexer++) {

            cout << formatcolumn(formatinteger(indexer + 1) + ".", 4)
                << formatcolumn(sectorgraph->zonename(coverageedges[indexer].departure), 22)
                << " <-> "
                << formatcolumn(sectorgraph->zonename(coverageedges[indexer].arrivalzone), 22)
                << coverageedges[indexer].corridortime << " s\n";
        }

        cout << "Corridors used: " << coveragecount
            << "   Total radar cost: " << totalduration
            << " s\n";

        if (coveragecount < networksize - 1)
            cout << "Notice / airspace is disconnected, "
            << "this is a spanning forest.\n";
    }

    void checknetworklinks() {

        if (coveragecount == 0)
            return;

        cout << "\n Verifying connectivity "
            << "(remove one MST edge at a time)\n";

        if (coveragecount == networksize - 1)
            cout << "Full MST connects all "
            << networksize << " sectors: YES\n";

        else
            cout << "Full MST connects all sectors: "
            << "NO (graph itself is disconnected)\n";

        for (int ignored = 0; ignored < coveragecount; ignored++) {

            bool* seen = new bool[networksize];

            for (int indexer = 0; indexer < networksize; indexer++)
                seen[indexer] = false;

            seen[0] = true;

            for (int sortpass = 0; sortpass < networksize; sortpass++) {

                for (int indexer = 0; indexer < coveragecount; indexer++) {

                    if (indexer == ignored)
                        continue;

                    int departure = coverageedges[indexer].departure;
                    int arrivalzone = coverageedges[indexer].arrivalzone;

                    if (seen[departure])
                        seen[arrivalzone] = true;

                    if (seen[arrivalzone])
                        seen[departure] = true;
                }
            }

            bool reachable = true;

            for (int indexer = 0; indexer < networksize; indexer++) {

                if (!seen[indexer]) {
                    reachable = false;
                    break;
                }
            }

            cout << "Without "
                << formatcolumn(sectorgraph->zonename(coverageedges[ignored].departure)
                    + " - "
                    + sectorgraph->zonename(coverageedges[ignored].arrivalzone), 40)
                << ": "
                << (reachable ? "still connected" : "DISCONNECTED")
                << "\n";

            delete[] seen;
        }
    }
};

// Module 11: FILE PERSISTENCE & LEADERBOARD

struct scenarioevent {
    int clocktick; word aircrafttype, fields[13]; bool processed;
    scenarioevent() : clocktick(0), processed(false) {}
};

struct leaderrow {
    word controller, outcome; int reputation, elapsedticks, accidents, takeovers, incursions; word timestamp;
    leaderrow() : reputation(0), elapsedticks(0), accidents(0), takeovers(0), incursions(0) {}
};

class leaderboard {
private:
    word scorefile;
    bool outranks(leaderrow leftoperand, leaderrow rightoperand) {
        if (leftoperand.outcome != rightoperand.outcome) return leftoperand.outcome == "WIN";
        if (leftoperand.reputation != rightoperand.reputation) return leftoperand.reputation > rightoperand.reputation;
        if (leftoperand.elapsedticks != rightoperand.elapsedticks) return leftoperand.elapsedticks > rightoperand.elapsedticks;
        return leftoperand.timestamp > rightoperand.timestamp;
    }
    int countresults() {
        ifstream stream(scorefile.characters());
        if (!stream) return 0;
        word recordline; int tally = 0;
        while (readrecord(stream, recordline)) {
            recordline = stripwhitespace(recordline);
            if (recordline != "" && recordline[0] != '#') tally++;
        }
        return tally;
    }
    word formattimestamp() {
        time_t currenttime = time(0); tm dateparts = {};
#ifdef _MSC_VER
        if (localtime_s(&dateparts, &currenttime) != 0) return "unknown";
#else
        tm* parsed = localtime(&currenttime);
        if (!parsed) return "unknown";
        dateparts = *parsed;
#endif
        const tm* localtimeparts = &dateparts;
        word monthtext = formatinteger(localtimeparts->tm_mon + 1);
        word daytext = formatinteger(localtimeparts->tm_mday); word hourtext = formatinteger(localtimeparts->tm_hour);
        word minutetext = formatinteger(localtimeparts->tm_min);
        if (monthtext.characterlength() < 2) monthtext = "0" + monthtext;
        if (daytext.characterlength() < 2) daytext = "0" + daytext;
        if (hourtext.characterlength() < 2) hourtext = "0" + hourtext;
        if (minutetext.characterlength() < 2) minutetext = "0" + minutetext;
        return formatinteger(localtimeparts->tm_year + 1900) + "-" + monthtext + "-" + daytext + " " + hourtext + ":" + minutetext;
    }
public:
    leaderboard() { scorefile = "leaderboard.txt"; }
    int importaircraft(word filepath, registration& catalog) {
        ifstream stream(filepath.characters());
        if (!stream) {
            cout << "Notice / " << filepath << " not found. Starting with no flights.\n";
            return 0;
        }
        word recordline; int imported = 0, recordnumber = 0;
        while (readrecord(stream, recordline)) {
            recordnumber++; recordline = stripwhitespace(recordline);
            if (recordline == "" || recordline[0] == '#') continue;
            word fields[12]; int tally = splitrecord(recordline, fields, 12); bool validpassengers = false, validfuel = false, validarrival = false, validpriority = false;
            flight* payload = new flight;
            if (tally >= 12) {
                payload->flightcode = uppercasetext(fields[0]); payload->aircrafttype = fields[1]; payload->carrier = fields[2];
                payload->departurecity = fields[3]; payload->arrivalcity = fields[4];
                payload->occupants = parseinteger(fields[5], validpassengers); payload->fuelremaining = parseinteger(fields[6], validfuel);
                payload->zone = fields[7]; payload->landingstrip = fields[8]; payload->arrivaltick = parseinteger(fields[9], validarrival);
                payload->urgency = parseinteger(fields[10], validpriority); payload->captain = fields[11];
            }
            if (tally < 12 || !validpassengers || !validfuel || !validarrival || !validpriority || payload->urgency < 1 || payload->urgency > 9 ||
                payload->urgency == 4) {
                cout << "Notice / " << filepath << " line " << recordnumber << " is corrupt, skipped.\n";
                delete payload;
                continue;
            }
            payload->timewindow = urgencydeadline(payload->urgency);
            if (catalog.catalogaircraft(payload))
                imported++;
            else
                delete payload;
        }
        return imported;
    }
    int importstaff(word filepath, registration& catalog) {
        ifstream stream(filepath.characters());
        if (!stream) {
            cout << "Notice / " << filepath << " not found. No crew loaded.\n";
            return 0;
        }
        word recordline; int imported = 0;
        while (readrecord(stream, recordline)) {
            recordline = stripwhitespace(recordline);
            if (recordline == "" || recordline[0] == '#') continue;
            word fields[4];
            if (splitrecord(recordline, fields, 4) < 4) continue;
            crew staffmember; staffmember.identifier = fields[0]; staffmember.label = fields[1]; staffmember.duty = fields[2];
            staffmember.assignedflight = uppercasetext(fields[3]); catalog.recordstaff(staffmember); imported++;
        }
        return imported;
    }
    bool importnetwork(word filepath, spacegraph& sectorgraph) {
        ifstream stream(filepath.characters());
        if (!stream) {
            cout << "Notice / " << filepath << " not found.\n";
            return false;
        }
        word recordline;
        while (readrecord(stream, recordline)) {
            recordline = stripwhitespace(recordline);
            if (recordline == "" || recordline[0] == '#') continue;
            word fields[4]; int tally = splitrecord(recordline, fields, 4); word category = uppercasetext(fields[0]);
            if (category == "SECTOR" && tally >= 2)
                sectorgraph.createzone(fields[1]);
            else if (category == "RUNWAY" && tally >= 2)
                sectorgraph.createzone(fields[1], true, tally >= 3 && uppercasetext(fields[2]) == "EMERGENCY");
            else if (category == "CORRIDOR" && tally >= 4) {
                bool validnumber = false; int durationseconds = parseinteger(fields[3], validnumber);
                if (!validnumber || !sectorgraph.connectzones(fields[1], fields[2], durationseconds))
                    cout << "Notice / bad corridor line: " << recordline << "\n";
            }
        }
        return sectorgraph.countzones() > 0;
    }
    int importscenario(word filepath, scenarioevent*& scenarios) {
        scenarios = nullptr; ifstream stream(filepath.characters());
        if (!stream) {
            cout << "Notice / " << filepath << " not found. No flights will spawn.\n";
            return 0;
        }
        word recordline; int overallcount = 0;
        while (readrecord(stream, recordline)) {
            recordline = stripwhitespace(recordline);
            if (recordline != "" && recordline[0] != '#') overallcount++;
        }
        if (overallcount == 0) return 0;
        scenarios = new scenarioevent[overallcount]; stream.clear(); stream.seekg(0); int tally = 0;
        while (readrecord(stream, recordline) && tally < overallcount) {
            recordline = stripwhitespace(recordline);
            if (recordline == "" || recordline[0] == '#') continue;
            scenarioevent element; int fieldcount = splitrecord(recordline, element.fields, 13); bool validnumber = false;
            element.clocktick = parseinteger(element.fields[0], validnumber); element.aircrafttype = uppercasetext(element.fields[1]);
            element.processed = false;
            bool accepted = validnumber && ((element.aircrafttype == "FLIGHT" && fieldcount >= 13) ||
                (element.aircrafttype == "MISSING" && fieldcount >= 6));
            if (!accepted) {
                cout << "Notice / bad scenario line skipped: " << recordline << "\n";
                continue;
            }
            scenarios[tally] = element; tally++;
        }
        return tally;
    }
    void appendresult(word operatorname, word outcome, int reputation, int elapsedticks, int accidents, int takeovers,
        int incursions) {
        int ordinal = countresults() + 1; bool created = (ordinal == 1);
        ofstream stream(scorefile.characters(), ios::app);
        if (!stream) {
            cout << "Error / could not write " << scorefile << "\n";
            return;
        }
        if (created) stream << "#|CRO|Result|Cred|Ticks|Crash|Hijack|Breach|Date\n";
        stream << ordinal << "|" << operatorname << "|" << outcome << "|" << reputation << "|" << elapsedticks << "|"
            << accidents << "|" << takeovers << "|" << incursions << "|" << formattimestamp() << "\n";
        cout << "Result saved to " << scorefile << "\n";
    }
    void printrankings() {
        int overallcount = countresults(); cout << "\n LEADER BOARD\n";
        if (overallcount == 0) {
            cout << "No games played yet.\n";
            return;
        }
        leaderrow* rankings = new leaderrow[overallcount]; ifstream stream(scorefile.characters()); word recordline; int tally = 0;
        while (readrecord(stream, recordline) && tally < overallcount) {
            recordline = stripwhitespace(recordline);
            if (recordline == "" || recordline[0] == '#') continue;
            word fields[9];
            if (splitrecord(recordline, fields, 9) < 9) continue;
            bool validnumber = false; rankings[tally].controller = fields[1]; rankings[tally].outcome = fields[2];
            rankings[tally].reputation = parseinteger(fields[3], validnumber); rankings[tally].elapsedticks = parseinteger(fields[4], validnumber);
            rankings[tally].accidents = parseinteger(fields[5], validnumber); rankings[tally].takeovers = parseinteger(fields[6], validnumber);
            rankings[tally].incursions = parseinteger(fields[7], validnumber); rankings[tally].timestamp = fields[8]; tally++;
        }
        for (int indexer = 1; indexer < tally; indexer++) {
            leaderrow lookupkey = rankings[indexer]; int offsetter = indexer - 1;
            while (offsetter >= 0 && outranks(lookupkey, rankings[offsetter])) {
                rankings[offsetter + 1] = rankings[offsetter]; offsetter--;
            }
            rankings[offsetter + 1] = lookupkey;
        }
        cout << formatcolumn("#", 4) << formatcolumn("CRO", 16) << formatcolumn("Result", 8) << formatcolumn("Cred", 6)
            << formatcolumn("Ticks", 7) << formatcolumn("Crash", 7) << formatcolumn("Hijack", 8) << formatcolumn("Breach", 8)
            << "Date\n";
        for (int indexer = 0; indexer < tally; indexer++) {
            cout << formatcolumn(formatinteger(indexer + 1), 4) << formatcolumn(rankings[indexer].controller, 16) << formatcolumn(rankings[indexer].outcome, 8)
                << formatcolumn(formatinteger(rankings[indexer].reputation), 6) << formatcolumn(formatinteger(rankings[indexer].elapsedticks), 7)
                << formatcolumn(formatinteger(rankings[indexer].accidents), 7) << formatcolumn(formatinteger(rankings[indexer].takeovers), 8)
                << formatcolumn(formatinteger(rankings[indexer].incursions), 8) << rankings[indexer].timestamp << "\n";
        }
        delete[] rankings;
    }
    bool showfile(word filepath) {
        ifstream stream(filepath.characters());
        if (!stream) return false;
        word recordline;
        while (readrecord(stream, recordline)) cout << recordline << "\n";
        return true;
    }
};

// Module 10: GAME LOOP & UI

struct missingflight {
    word missingcode, previoussector; int deadlinewindow, reputationfloor, scheduledtick; missingflight* following;
    missingflight() : deadlinewindow(0), reputationfloor(0), scheduledtick(0), following(nullptr) {}
};

class gameengine {
private:
    registration catalog; emergencylanding dispatch; commandhistory commandlog; bstflight manifest; avlflight balancedindex;
    spacegraph sectorgraph; radarsweep scanner; routefinder navigator; radarmst coveragemap; leaderboard scoreboard;
    missingflight* firstmissing; scenarioevent* scenarios; int scenariocount; word controllername;
    int clocktick, ticklimit, initialreputation, turnbudget, reputation, remainingactions, accidents, takeovers, incursions;
    int landingtotal, handledemergencies; bool finished, victory, towerimpaired; word lossreason;

    void awardreputation(int points) {
        reputation += points;
        if (reputation > 200) reputation = 200;
        cout << "   Credibility +" << points << "  (now " << reputation << ")\n";
    }
    void deductreputation(int points) {
        reputation -= points; cout << "   Credibility -" << points << "  (now " << reputation << ")\n";
        if (reputation <= 0) {
            reputation = 0; finishsession("Credibility reached zero");
        }
    }
    void rejectcommand(word notice) {
        cout << "Error / " << notice << "\n"; int deduction = 5;
        if (towerimpaired) deduction = 10;
        deductreputation(deduction);
    }
    void finishsession(word explanation) {
        if (finished) return;
        finished = true; victory = false; lossreason = explanation;
        cout << "\n!!! GAME OVER: " << explanation << " !!!\n";
    }
    void reschedulearrival(flight* payload) {
        dispatch.withdrawflight(payload->flightcode);
        if (payload->condition == "active") dispatch.schedulearrival(payload);
    }
    void purgeflight(word flightcode) {
        dispatch.withdrawflight(flightcode); manifest.discardentry(flightcode); balancedindex.discardentry(flightcode);
        flight* payload = catalog.withdrawflight(flightcode);
        if (payload != nullptr) delete payload;
    }
    void refreshtower() {
        bool impaired = false; flightnode* treenode = catalog.firstflight();
        while (treenode != nullptr) {
            flight* payload = treenode->payload;
            if (payload->urgency == 3 && clocktick - payload->alarmtick >= payload->timewindow + 1) impaired = true;
            treenode = treenode->following;
        }
        if (impaired && !towerimpaired)
            cout << "!! CONTROL TOWER DEGRADED: routing actions now cost 2 actions !!\n";
        if (!impaired && towerimpaired) cout << "Control Tower back online.\n";
        towerimpaired = impaired;
    }
    void selectdisruption(flight* payload) {
        int overallcount = sectorgraph.countzones();
        for (int trial = 0; trial < 50 && overallcount > 0; trial++) {
            int departure = rand() % overallcount; int neighborcount = 0; edgenode* corridor = sectorgraph.neighborlist(departure);
            while (corridor != nullptr) {
                neighborcount++; corridor = corridor->following;
            }
            if (neighborcount == 0) continue;
            int candidate = rand() % neighborcount; corridor = sectorgraph.neighborlist(departure);
            while (candidate > 0) {
                corridor = corridor->following; candidate--;
            }
            payload->disruptionstart = departure; payload->disruptionend = corridor->arrivalzone; payload->disruptionweight = corridor->corridortime;
            payload->blockedlink = false;
            return;
        }
    }
    void activateemergency(flight* payload) {
        word attackers[3] = { "Dart Jet", "Overflow Jet", "Dangling Jet" };
        word attackmotive[3] = { "Political", "Criminal", "Unknown" };
        int attackwindow[3] = { 2, 3, 2 };
        word intrudergroups[3] = { "Phantom Root", "Leak Air", "Crack Heap" };
        word intrudermotive[3] = { "Radar Tampering", "Communication Jamming", "Control Tower Intrusion" };
        int disruptionwindow[3] = { 2, 3, 1 };
        payload->alarmtick = clocktick; payload->timewindow = urgencydeadline(payload->urgency); int entry = payload->urgency;
        if (entry == 1) {
            cout << "*** MAYDAY MAYDAY MAYDAY *** Bandit " << payload->flightcode << " (" << payload->carrier
                << ") entered " << payload->zone << ". Check six, hostile on your tail!\n";
            int hostileflights = 0; flightnode* treenode = catalog.firstflight();
            while (treenode != nullptr) {
                if (treenode->payload->urgency == 1 && treenode->payload->zone == payload->zone) hostileflights++;
                treenode = treenode->following;
            }
            if (hostileflights > 1)
                cout << "*** FURBALL! " << hostileflights << " hostiles in " << payload->zone << " ***\n";
        }
        else if (entry == 2) {
            int candidate = rand() % 3; payload->adversary = attackers[candidate]; payload->timewindow = attackwindow[candidate];
            cout << "*** MAYDAY MAYDAY MAYDAY *** " << payload->flightcode << " suspected hijack by "
                << attackers[candidate] << " (" << attackmotive[candidate] << "). Intercept within " << payload->timewindow
                << " ticks!\n";
        }
        else if (entry == 3) {
            int candidate = rand() % 3; payload->adversary = intrudergroups[candidate]; payload->timewindow = disruptionwindow[candidate];
            selectdisruption(payload);
            cout << "*** CYBER ALERT *** " << intrudergroups[candidate] << " (" << intrudermotive[candidate]
                << ") attacking via " << payload->flightcode << ". Corridor " << sectorgraph.zonename(payload->disruptionstart)
                << " - " << sectorgraph.zonename(payload->disruptionend) << " DEGRADED. Counter within " << payload->timewindow
                << " ticks!\n";
        }
        else if (entry == 5 || entry == 7) {
            cout << "PAN-PAN PAN-PAN PAN-PAN: " << payload->flightcode << " reports "
                << (entry == 5 ? "Bingo fuel" : "weather diversion") << ".\n";
        }
        else if (entry == 6 || entry == 8) {
            cout << "MAYDAY: " << payload->flightcode << " reports "
                << (entry == 6 ? "onboard medical emergency" : "engine/system failure") << ".\n";
        }
    }
    bool admitflight(flight* payload) {
        payload->arrivaltick = clocktick; payload->condition = "active";
        if (!catalog.catalogaircraft(payload)) return false;
        manifest.storeentry(payload); balancedindex.storeentry(payload); activateemergency(payload); dispatch.schedulearrival(payload);
        cout << "New flight " << payload->flightcode << " (" << urgencylabel(payload->urgency) << ") entered at "
            << payload->zone << ".\n";
        return true;
    }
    void completearrival(flight* payload, word landingstrip) {
        cout << "LANDED: " << payload->flightcode << " on " << landingstrip << ". Roger, welcome home.\n";
        if (payload->urgency <= 8 && !sectorgraph.supportsemergencies(landingstrip)) {
            cout << "   Emergency landed on a non-emergency runway!\n"; deductreputation(10);
        }
        if (payload->urgency <= 8) handledemergencies++;
        landingtotal++; awardreputation(2); commandlog.recordcommand(clocktick, "Landed", payload->flightcode);
        purgeflight(payload->flightcode);
    }
    void recordcrash(flight* payload, word motive) {
        cout << "SQUAWK 7700 ... " << payload->flightcode << " " << motive << "!\n"; accidents++;
        commandlog.recordcommand(clocktick, "Crashed", payload->flightcode); deductreputation(50);
        finishsession("Crash of " + payload->flightcode + " (" + motive + ")"); purgeflight(payload->flightcode);
    }
    flight* promptflight() {
        word flightcode = uppercasetext(prompttext("Enter flight callsign: "));
        flight* payload = catalog.flightlookup.locate(flightcode);
        if (payload == nullptr) rejectcommand("flight " + flightcode + " does not exist.");
        return payload;
    }
    int promptzone(bool stripsonly, word request) {
        sectorgraph.printzonechoices(stripsonly); int slotindex = promptinteger(request);
        if (slotindex < 0 || slotindex >= sectorgraph.countzones() || (stripsonly && !sectorgraph.islandingstrip(slotindex))) {
            rejectcommand("non-existent sector/runway.");
            return -1;
        }
        return slotindex;
    }
    word pickzone() {
        int overallcount = sectorgraph.countzones();
        for (int trial = 0; trial < 100; trial++) {
            int slotindex = rand() % overallcount;
            if (!sectorgraph.islandingstrip(slotindex) && sectorgraph.zonename(slotindex) != "Restricted Zone")
                return sectorgraph.zonename(slotindex);
        }
        return "Control Tower";
    }
    word picklandingstrip(bool urgentonly) {
        int overallcount = sectorgraph.countzones();
        for (int trial = 0; trial < 100; trial++) {
            int slotindex = rand() % overallcount;
            if (sectorgraph.islandingstrip(slotindex) && (!urgentonly || sectorgraph.supportsemergencies(sectorgraph.zonename(slotindex))))
                return sectorgraph.zonename(slotindex);
        }
        return "Runway 12";
    }
    void trackmissing(word label, word zone, int timewindow, int trigger) {
        missingflight* treenode = new missingflight; treenode->missingcode = uppercasetext(label);
        treenode->previoussector = zone; treenode->deadlinewindow = timewindow; treenode->reputationfloor = trigger;
        treenode->scheduledtick = clocktick; treenode->following = firstmissing; firstmissing = treenode;
        cout << "SQUAWK 7600: " << treenode->missingcode << " went silent near " << zone << ". Locate within "
            << timewindow << " ticks (needs credibility >= " << trigger << ").\n";
    }
    void stoptracking(missingflight* destinationzone) {
        missingflight* prior = nullptr; missingflight* cursor = firstmissing;
        while (cursor != nullptr) {
            if (cursor == destinationzone) {
                if (prior == nullptr)
                    firstmissing = cursor->following;
                else
                    prior->following = cursor->following;
                delete cursor;
                return;
            }
            prior = cursor; cursor = cursor->following;
        }
    }
    void printmissingflights() {
        cout << "\n Missing Flights\n";
        if (firstmissing == nullptr) {
            cout << "No missing flights.\n";
            return;
        }
        missingflight* cursor = firstmissing; int ordinal = 1;
        while (cursor != nullptr) {
            int leftbranch = cursor->deadlinewindow - (clocktick - cursor->scheduledtick);
            cout << ordinal << ". " << formatcolumn(cursor->missingcode, 8) << " last seen "
                << formatcolumn(cursor->previoussector, 22) << " ticks left " << formatcolumn(formatinteger(leftbranch), 4)
                << " needs cred >= " << cursor->reputationfloor << "\n";
            cursor = cursor->following; ordinal++;
        }
    }
    void resetmissing() {
        while (firstmissing != nullptr) {
            missingflight* saved = firstmissing; firstmissing = firstmissing->following; delete saved;
        }
    }
    void importrules() {
        ticklimit = 30; initialreputation = 100; turnbudget = 2; ifstream stream("rules.txt");
        if (!stream) {
            cout << "Notice / rules.txt missing, using default rules.\n";
            return;
        }
        word recordline;
        while (readrecord(stream, recordline)) {
            recordline = stripwhitespace(recordline); int assignmentposition = -1;
            for (int indexer = 0; indexer < (int)recordline.characterlength(); indexer++)
                if (recordline[indexer] == '=') assignmentposition = indexer;
            if (assignmentposition == -1 || recordline[0] == '#') continue;
            word lookupkey = stripwhitespace(recordline.slicetext(0, assignmentposition));
            if (lookupkey != "max_ticks" && lookupkey != "start_credibility" && lookupkey != "actions_per_turn") continue;
            bool validnumber = false; int quantity = parseinteger(recordline.slicetext(assignmentposition + 1), validnumber);
            if (!validnumber || quantity <= 0) {
                cout << "Notice / corrupt rule \"" << recordline << "\", default kept.\n";
                continue;
            }
            if (lookupkey == "max_ticks")
                ticklimit = quantity;
            else if (lookupkey == "start_credibility" && quantity <= 200)
                initialreputation = quantity;
            else if (lookupkey == "actions_per_turn")
                turnbudget = quantity;
        }
    }
    void seedairspace() {
        sectorgraph.resetstorage(); sectorgraph.createzone("Control Tower"); sectorgraph.createzone("Air Segment");
        sectorgraph.createzone("Cache Fly"); sectorgraph.createzone("Syntax Sector"); sectorgraph.createzone("Alpha Tree");
        sectorgraph.createzone("Restricted Zone"); sectorgraph.createzone("Holding Pattern Delta");
        sectorgraph.createzone("Runway 12", true, true); sectorgraph.createzone("Runway 04", true, false);
        sectorgraph.createzone("Runway 17", true, false); sectorgraph.createzone("Runway 09", true, true);
        sectorgraph.connectzones("Control Tower", "Runway 12", 60);
        sectorgraph.connectzones("Control Tower", "Air Segment", 60);
        sectorgraph.connectzones("Control Tower", "Syntax Sector", 60);
        sectorgraph.connectzones("Control Tower", "Holding Pattern Delta", 30);
        sectorgraph.connectzones("Air Segment", "Runway 04", 30); sectorgraph.connectzones("Air Segment", "Cache Fly", 30);
        sectorgraph.connectzones("Cache Fly", "Runway 09", 30); sectorgraph.connectzones("Syntax Sector", "Runway 17", 30);
        sectorgraph.connectzones("Syntax Sector", "Alpha Tree", 60);
        sectorgraph.connectzones("Holding Pattern Delta", "Alpha Tree", 90);
        sectorgraph.connectzones("Alpha Tree", "Restricted Zone", 60);
    }
    void initializesession() {
        catalog.resetrecords(); dispatch.resetrecords(); commandlog.resetrecords(); manifest.resetindex(); balancedindex.resetindex();
        sectorgraph.resetstorage(); resetmissing();
        if (scenarios != nullptr) delete[] scenarios;
        scenarios = nullptr; scenariocount = 0; clocktick = 0; accidents = 0; takeovers = 0; incursions = 0; landingtotal = 0;
        handledemergencies = 0; finished = false; victory = false; towerimpaired = false; lossreason = "";
    }
    void promptcontroller() {
        while (true) {
            word label = prompttext("Enter CRO name (no spaces): ");
            if (label == "") {
                cout << "Error / name cannot be empty.\n";
                continue;
            }
            bool forbiddenchar = false, containsspace = false;
            for (int indexer = 0; indexer < (int)label.characterlength(); indexer++) {
                if (label[indexer] == '|') forbiddenchar = true;
                if (label[indexer] == ' ') containsspace = true;
            }
            if (forbiddenchar) {
                cout << "Error / '|' is not allowed in a name.\n";
                continue;
            }
            if (containsspace) {
                int selection = promptinteger("Name has spaces. Replace them with [1] underscore _  or [2] dot .: ");
                if (selection != 1 && selection != 2) {
                    cout << "Error / choose 1 or 2.\n";
                    continue;
                }
                char substitute = '_';
                if (selection == 2) substitute = '.';
                for (int indexer = 0; indexer < (int)label.characterlength(); indexer++)
                    if (label[indexer] == ' ') label[indexer] = substitute;
            }
            controllername = label; cout << "Welcome, CRO " << controllername << ".\n";
            return;
        }
    }
    void shufflearrivals() {
        int* arrivals = new int[scenariocount + 1], tally = 0;
        for (int indexer = 0; indexer < scenariocount; indexer++) {
            if (scenarios[indexer].aircrafttype == "FLIGHT") {
                arrivals[tally] = indexer; tally++;
            }
        }
        for (int indexer = tally - 1; indexer > 0; indexer--) {
            int offsetter = rand() % (indexer + 1); int saved = scenarios[arrivals[indexer]].clocktick;
            scenarios[arrivals[indexer]].clocktick = scenarios[arrivals[offsetter]].clocktick; scenarios[arrivals[offsetter]].clocktick = saved;
        }
        delete[] arrivals;
    }
    void activateimportedflights() {
        flightnode* treenode = catalog.firstflight();
        while (treenode != nullptr) {
            flight* payload = treenode->payload; payload->arrivaltick = 0; manifest.storeentry(payload); balancedindex.storeentry(payload);
            activateemergency(payload); dispatch.schedulearrival(payload); treenode = treenode->following;
        }
    }
    void activatescheduled() {
        for (int indexer = 0; indexer < scenariocount; indexer++) {
            if (scenarios[indexer].processed || scenarios[indexer].clocktick != clocktick) continue;
            scenarios[indexer].processed = true; word* entry = scenarios[indexer].fields; bool validnumber = false;
            if (scenarios[indexer].aircrafttype == "MISSING") {
                bool validfuel = false; int timewindow = parseinteger(entry[4], validnumber); int trigger = parseinteger(entry[5], validfuel);
                if (validnumber && validfuel && sectorgraph.lookupzone(entry[3]) != -1) trackmissing(entry[2], entry[3], timewindow, trigger);
                continue;
            }
            flight* payload = new flight; payload->flightcode = uppercasetext(entry[2]); payload->aircrafttype = entry[3];
            payload->carrier = entry[4]; payload->departurecity = entry[5]; payload->arrivalcity = entry[6];
            payload->occupants = parseinteger(entry[7], validnumber); payload->fuelremaining = parseinteger(entry[8], validnumber); payload->zone = entry[9];
            payload->landingstrip = entry[10]; payload->urgency = parseinteger(entry[11], validnumber); payload->captain = entry[12];
            if (uppercasetext(payload->captain) == "RANDOM") payload->captain = catalog.pickcaptain();
            if (payload->urgency < 1 || payload->urgency > 9 || payload->urgency == 4 ||
                sectorgraph.lookupzone(payload->zone) == -1 || sectorgraph.lookupzone(payload->landingstrip) == -1) {
                cout << "Notice / scenario flight " << payload->flightcode << " has bad data, skipped.\n";
                delete payload;
                continue;
            }
            if (!admitflight(payload)) delete payload;
        }
    }
    void stepclock() {
        clocktick++;
        cout << "\nAdvancing to tick " << clocktick << "/" << ticklimit
            << " <<<<<<<<<<<<<<<<<<\n";
        int overallcount = catalog.countaircraft(); flight** chain = new flight * [overallcount + 1];
        word* motives = new word[overallcount + 1]; int tally = 0; flightnode* treenode = catalog.firstflight();
        while (treenode != nullptr) {
            if (treenode->payload->condition == "cleared") {
                chain[tally] = treenode->payload; tally++;
            }
            treenode = treenode->following;
        }
        for (int indexer = 0; indexer < tally; indexer++) completearrival(chain[indexer], chain[indexer]->landingstrip);
        treenode = catalog.firstflight();
        while (treenode != nullptr) {
            flight* payload = treenode->payload;
            if (payload->zone != payload->landingstrip) {
                word following = navigator.choosehop(payload->zone, payload->landingstrip);
                if (following == "")
                    cout << "Holding Pattern: " << payload->flightcode << " has no route to " << payload->landingstrip
                    << ".\n";
                else
                    payload->zone = following;
            }
            treenode = treenode->following;
        }
        catalog.refreshflightlist(); tally = 0; treenode = catalog.firstflight();
        while (treenode != nullptr && !finished) {
            flight* payload = treenode->payload;
            int elapsed = clocktick - payload->alarmtick, entry = payload->urgency, leftbranch = payload->timewindow - elapsed;
            if (payload->fuelremaining <= 0) {
                chain[tally] = payload; motives[tally] = "ran out of fuel"; tally++;
            }
            else if (entry == 1 && elapsed >= payload->timewindow) {
                cout << "War aircraft " << payload->flightcode << " was not handled in time!\n"; incursions++;
                finishsession("War failure - mission fail (" + payload->flightcode + ")");
            }
            else if (entry == 2 && elapsed >= payload->timewindow) {
                cout << "Hijack of " << payload->flightcode << " by " << payload->adversary << " succeeded!\n"; takeovers++;
                deductreputation(20); finishsession("Hijack of " + payload->flightcode);
            }
            else if (entry == 3) {
                if (elapsed >= payload->timewindow && !payload->blockedlink) {
                    sectorgraph.disconnectzones(payload->disruptionstart, payload->disruptionend); payload->blockedlink = true;
                    cout << "CYBER: " << payload->adversary << " disabled corridor "
                        << sectorgraph.zonename(payload->disruptionstart) << " - " << sectorgraph.zonename(payload->disruptionend) << "!\n";
                    deductreputation(15);
                }
                if (elapsed >= payload->timewindow + 2) {
                    incursions++; finishsession("Cyber breach by " + payload->adversary);
                }
            }
            else if ((entry == 5 || entry == 7 || entry == 8) && elapsed >= payload->timewindow) {
                chain[tally] = payload;
                if (entry == 5) motives[tally] = "fuel emergency not landed";
                if (entry == 7) motives[tally] = "forced crash in bad weather";
                if (entry == 8) motives[tally] = "mechanical failure blast";
                tally++;
            }
            else if (entry == 6 && elapsed >= payload->timewindow) {
                cout << "Passenger casualty on " << payload->flightcode << " (medical not landed in time).\n";
                deductreputation(20); payload->urgency = 9; payload->alarmtick = clocktick;
                payload->timewindow = urgencydeadline(9); reschedulearrival(payload);
            }
            else if (entry == 9 && elapsed >= payload->timewindow) {
                cout << payload->flightcode << " waited too long, now low on fuel.\n"; payload->urgency = 5;
                activateemergency(payload); reschedulearrival(payload);
            }
            else if ((entry == 5 || entry == 7 || entry == 8 || entry == 2 || entry == 1) && leftbranch == 1) {
                cout << "SQUAWK 7700: " << payload->flightcode << " (" << urgencylabel(entry)
                    << ") fails next tick!\n";
            }
            treenode = treenode->following;
        }
        for (int indexer = 0; indexer < tally; indexer++) recordcrash(chain[indexer], motives[indexer]);
        delete[] chain; delete[] motives;
        if (finished) return;
        refreshtower(); missingflight* cursor = firstmissing;
        while (cursor != nullptr && !finished) {
            if (clocktick - cursor->scheduledtick >= cursor->deadlinewindow) {
                cout << "ALARM: missing flight " << cursor->missingcode << " breached the Restricted Zone!\n";
                incursions++; finishsession("Restricted Zone breach by missing flight " + cursor->missingcode);
            }
            cursor = cursor->following;
        }
        if (finished) return;
        activatescheduled(); commandlog.resetrecovery();
    }
    void printradarstatus() {
        cout << "\nRadar status / Tick " << (clocktick < 10 ? "0" : "") << clocktick << "/" << ticklimit
            << "\n";
        cout << "CRO: " << controllername << "   Credibility: " << reputation
            << "   Tower: " << (towerimpaired ? "DEGRADED" : "ONLINE") << "\n";
        cout << "Flights: " << catalog.countaircraft() << "   Normal queue: " << dispatch.countnormalarrivals()
            << "   Emergencies: " << dispatch.counturgentarrivals() << "   Landed: " << landingtotal << "\n";
        cout << formatcolumn("Callsign", 9) << formatcolumn("Pilot", 22) << formatcolumn("Sector", 22)
            << formatcolumn("Runway", 10) << formatcolumn("Fuel", 5) << formatcolumn("Priority", 11) << formatcolumn("Left", 5)
            << "Status\n";
        flightnode* treenode = catalog.firstflight();
        while (treenode != nullptr) {
            flight* payload = treenode->payload; word leftbranch = "-";
            if (payload->urgency <= 8) leftbranch = formatinteger(payload->timewindow - (clocktick - payload->alarmtick));
            cout << formatcolumn(payload->flightcode, 9) << formatcolumn(payload->captain, 22) << formatcolumn(payload->zone, 22)
                << formatcolumn(payload->landingstrip, 10) << formatcolumn(formatinteger(payload->fuelremaining), 5)
                << formatcolumn(urgencylabel(payload->urgency), 11) << formatcolumn(leftbranch, 5) << payload->condition << "\n";
            treenode = treenode->following;
        }
        treenode = catalog.firstflight();
        while (treenode != nullptr) {
            flight* payload = treenode->payload;
            if (payload->fuelremaining <= 3)
                cout << "  ! Bingo fuel: " << payload->flightcode << " has " << payload->fuelremaining << " ticks of fuel\n";
            if (payload->urgency == 3)
                cout << "  ! Corridor " << sectorgraph.zonename(payload->disruptionstart) << " - "
                << sectorgraph.zonename(payload->disruptionend) << (payload->blockedlink ? " DISABLED" : " degraded")
                << " by " << payload->adversary << "\n";
            if (payload->urgency == 9 && payload->condition == "active" && !dispatch.hasnourgentarrivals())
                cout << "  ~ Holding Pattern: " << payload->flightcode << " delayed by emergencies\n";
            treenode = treenode->following;
        }
        if (firstmissing != nullptr) printmissingflights();
    }
    void printcommandmenu() {
        cout << "\n";
        if (!scoreboard.showfile("gamemenu.txt")) {
            cout << "MayDay-404 / Control commands\n"
                << "1) Register Aircraft            13) Display Pending Arrivals\n"
                << "2) Register Crew Member         14) Display Crew Members\n"
                << "3) Search Flight by Call Sign   15) Display Flight Records\n"
                << "4) Add Normal Arrival           16) Display Airspace Network\n"
                << "5) Add Emergency Arrival        17) BFS Radar Sweep\n"
                << "6) Process Next Landing         18) DFS Sector Traversal\n"
                << "7) Clear Flight for Runway      19) Search for Missing Flight\n"
                << "8) Reroute Flight               20) Find Fastest Route to Runway\n"
                << "9) Intercept Aircraft           21) Generate Minimum Radar Coverage\n"
                << "10) Escalate Priority            22) Compare BST and AVL Heights\n"
                << "11) Counter Cyber Attack         23) End Turn/Advance Tick\n"
                << "12) Undo Last Command            24) Exit to Main Menu\n"
                << "\n";
        }
    }
    void printmissionresult() {
        if (victory)
            cout << "\nMission result: Victory\n";
        else
            cout << "\nMission result: Defeat\n";
        cout << "Controller: " << controllername << "\n";
        cout << "Final credibility: " << reputation << "\n";
        cout << "Ticks completed: " << clocktick << "/" << ticklimit << "\n";
        cout << "Flights landed: " << landingtotal << "\n";
        cout << "Emergencies resolved: " << handledemergencies << "\n";
        if (!victory) cout << "Failure cause: " << lossreason << "\n";
    }

    void promptregistration() {
        flight* payload = new flight; payload->flightcode = uppercasetext(prompttext("Callsign (e.g. BB-101): "));
        if (payload->flightcode == "" || catalog.flightlookup.locate(payload->flightcode) != nullptr) {
            delete payload; rejectcommand("callsign is empty or already exists.");
            return;
        }
        payload->aircrafttype = prompttext("Aircraft type: "); payload->carrier = prompttext("Airline: ");
        payload->departurecity = prompttext("Origin: "); payload->arrivalcity = prompttext("Destination: ");
        payload->occupants = promptinteger("Passenger count: "); payload->fuelremaining = promptinteger("Fuel remaining (ticks): ");
        payload->captain = prompttext("Pilot name: ");
        if (payload->occupants < 0 || payload->fuelremaining <= 0) {
            delete payload; rejectcommand("passengers and fuel must be positive numbers.");
            return;
        }
        int zone = promptzone(false, "Current sector number: ");
        if (zone == -1) {
            delete payload;
            return;
        }
        int landingstrip = promptzone(true, "Assigned runway number: ");
        if (landingstrip == -1) {
            delete payload;
            return;
        }
        payload->zone = sectorgraph.zonename(zone); payload->landingstrip = sectorgraph.zonename(landingstrip);
        payload->urgency =
            promptinteger("Priority (1 War,2 Hijack,3 Cyber,5 Fuel,6 Medical,7 Weather,8 Mechanical,9 Normal): ");
        if (payload->urgency < 1 || payload->urgency > 9 || payload->urgency == 4) {
            delete payload; rejectcommand("invalid priority.");
            return;
        }
        if (admitflight(payload))
            commandlog.recordcommand(clocktick, "Register Aircraft", payload->flightcode);
        else
            delete payload;
    }
    void promptstaff() {
        crew staffmember; staffmember.identifier = prompttext("Employee ID: "); staffmember.label = prompttext("Name: ");
        int duty = promptinteger("Role 1) Pilot 2) Co-Pilot 3) Cabin Crew: ");
        staffmember.assignedflight = uppercasetext(prompttext("Assigned callsign: "));
        if (staffmember.identifier == "" || staffmember.label == "" || catalog.hasstaff(staffmember.identifier)) {
            rejectcommand("employee ID empty/duplicate or name empty.");
            return;
        }
        if (duty < 1 || duty > 3) {
            rejectcommand("invalid role.");
            return;
        }
        if (catalog.flightlookup.locate(staffmember.assignedflight) == nullptr) {
            rejectcommand("flight " + staffmember.assignedflight + " does not exist.");
            return;
        }
        if (duty == 1) staffmember.duty = "Pilot";
        if (duty == 2) staffmember.duty = "Co-Pilot";
        if (duty == 3) staffmember.duty = "Cabin Crew";
        catalog.recordstaff(staffmember);
        cout << "Crew member " << staffmember.label << " added to " << staffmember.assignedflight << ".\n";
        commandlog.recordcommand(clocktick, "Register Crew", staffmember.assignedflight);
    }
    void promptflightlookup() {
        flight* payload = promptflight();
        if (payload == nullptr) return;
        cout << "\nFound with hash table lookup:\n";
        cout << "Callsign: " << payload->flightcode << "\nType: " << payload->aircrafttype
            << "\nAirline: " << payload->carrier << "\nRoute: " << payload->departurecity << " > "
            << payload->arrivalcity << "\nPax: " << payload->occupants << "\nFuel: " << payload->fuelremaining
            << "\nSector: " << payload->zone << "\nRunway: " << payload->landingstrip
            << "\nPriority: " << payload->urgency << " (" << urgencylabel(payload->urgency) << ")"
            << "\nPilot: " << payload->captain << "\nStatus: " << payload->condition << "\n";
        if (payload->adversary != "") cout << "Threat: " << payload->adversary << "\n";
        cout << "Crew:\n"; catalog.printassignedcrew(payload->flightcode);
        commandlog.recordcommand(clocktick, "Search Flight", payload->flightcode);
    }
    void promptarrival(bool urgent) {
        word flightcode = uppercasetext(prompttext("Callsign: "));
        if (flightcode == "" || catalog.flightlookup.locate(flightcode) != nullptr) {
            rejectcommand("callsign is empty or already exists.");
            return;
        }
        int urgency = 9;
        if (urgent) {
            urgency = promptinteger(
                "Priority (1 War,2 Hijack,3 Cyber,4 Missing,5 Fuel,6 Medical,7 Weather,8 Mechanical): ");
            if (urgency < 1 || urgency > 8) {
                rejectcommand("emergency priority must be 1-8.");
                return;
            }
        }
        if (urgency == 4) {
            int zone = promptzone(false, "Last known sector number: ");
            if (zone == -1) return;
            trackmissing(flightcode, sectorgraph.zonename(zone), 9, 54);
            commandlog.recordcommand(clocktick, "Add Missing Flight", flightcode);
            return;
        }
        int fuelremaining = promptinteger("Fuel remaining (ticks): ");
        if (fuelremaining <= 0) {
            rejectcommand("fuel must be a positive number.");
            return;
        }
        flight* payload = new flight; payload->flightcode = flightcode; payload->aircrafttype = prompttext("Aircraft type: ");
        payload->carrier = "BlackBox"; payload->departurecity = "Unknown"; payload->arrivalcity = "Faisalabad";
        payload->occupants = rand() % 150 + 1; payload->fuelremaining = fuelremaining; payload->urgency = urgency;
        payload->captain = catalog.pickcaptain(); payload->zone = pickzone();
        payload->landingstrip = picklandingstrip(urgent);
        if (urgency == 1) {
            payload->carrier = "NullAir"; payload->zone = "Restricted Zone";
            if (sectorgraph.lookupzone("Restricted Zone") == -1) payload->zone = pickzone();
        }
        if (admitflight(payload))
            commandlog.recordcommand(clocktick, urgent ? "Add Emergency Arrival" : "Add Normal Arrival", flightcode);
        else
            delete payload;
    }
    void handlearrival() {
        flight* payload = dispatch.takepriorityarrival();
        if (payload == nullptr) {
            cout << "No pending arrivals.\n";
            return;
        }
        if (payload->urgency <= 3) {
            dispatch.schedulearrival(payload);
            rejectcommand(payload->flightcode + " is a " + urgencylabel(payload->urgency) +
                " threat. Intercept or counter it first.");
            return;
        }
        commandlog.recordcommand(clocktick, "Process Next Landing", payload->flightcode); completearrival(payload, payload->landingstrip);
    }
    void authorizearrival() {
        flight* payload = promptflight();
        if (payload == nullptr) return;
        if (payload->condition == "cleared") {
            rejectcommand(payload->flightcode + " is already cleared.");
            return;
        }
        if (payload->urgency == 2 || payload->urgency == 3) {
            rejectcommand("clearing " + payload->flightcode + " escalates the " + urgencylabel(payload->urgency) +
                " emergency. Use intercept/counter first.");
            return;
        }
        int landingstrip = promptzone(true, "Runway number: ");
        if (landingstrip == -1) return;
        int reward = 0, handled = 0;
        if (payload->urgency == 1) {
            reward = 30; handled = 1;
        }
        commandlog.recordrecovery(payload, "Clear Flight", reward, handled); payload->landingstrip = sectorgraph.zonename(landingstrip);
        payload->condition = "cleared"; dispatch.withdrawflight(payload->flightcode);
        cout << "CRO: " << payload->flightcode << ", vector to " << payload->landingstrip << ", Cleared for Landing.\n";
        cout << payload->captain << ": Wilco.\nCRO: Roger.\n";
        if (payload->urgency <= 8 && !sectorgraph.supportsemergencies(payload->landingstrip))
            cout << "Notice / emergency flight cleared to a non-emergency runway (-10 on landing).\n";
        if (reward > 0) {
            cout << "Bandit " << payload->flightcode << " forced down.\n"; awardreputation(reward);
            handledemergencies++;
        }
        commandlog.recordcommand(clocktick, "Clear Flight for Runway", payload->flightcode);
    }
    void divertflight() {
        flight* payload = promptflight();
        if (payload == nullptr) return;
        if (payload->condition != "active") {
            rejectcommand(payload->flightcode + " is already cleared to land.");
            return;
        }
        int landingstrip = promptzone(true, "New runway number: ");
        if (landingstrip == -1) return;
        if (sectorgraph.zonename(landingstrip) == payload->landingstrip) {
            rejectcommand("flight is already assigned to that runway.");
            return;
        }
        int handled = 0;
        if (payload->urgency == 7) handled = 1;
        commandlog.recordrecovery(payload, "Reroute Flight", 0, handled); payload->landingstrip = sectorgraph.zonename(landingstrip);
        cout << "CRO: " << payload->flightcode << ", vector to " << payload->landingstrip << ".\n";
        cout << payload->captain << ": Wilco.\nCRO: Roger.\n";
        route itinerary = navigator.planrunwayroute(payload->zone, payload->landingstrip); navigator.printitinerary(itinerary);
        if (handled == 1) {
            cout << "Weather diversion resolved for " << payload->flightcode << ".\n"; payload->urgency = 9;
            payload->alarmtick = clocktick; payload->timewindow = urgencydeadline(9); handledemergencies++;
        }
        reschedulearrival(payload); commandlog.recordcommand(clocktick, "Reroute Flight", payload->flightcode);
    }
    void dispatchinterceptors() {
        flight* payload = promptflight();
        if (payload == nullptr) return;
        if (payload->urgency != 1 && payload->urgency != 2) {
            rejectcommand(payload->flightcode + " is not a war or hijack flight.");
            return;
        }
        int reward = 20;
        if (payload->urgency == 1) reward = 30;
        commandlog.recordrecovery(payload, "Intercept Aircraft", reward, 1);
        cout << "Tally! Interceptors on " << payload->flightcode << ". ";
        if (payload->urgency == 1)
            cout << "Bandit escorted, aircraft return to normal flow.\n";
        else
            cout << "Hijack by " << payload->adversary << " countered.\n";
        payload->urgency = 9; payload->alarmtick = clocktick; payload->timewindow = urgencydeadline(9); awardreputation(reward);
        handledemergencies++; reschedulearrival(payload); commandlog.recordcommand(clocktick, "Intercept Aircraft", payload->flightcode);
    }
    void raiseurgency() {
        flight* payload = promptflight();
        if (payload == nullptr) return;
        int urgency = promptinteger("New priority (must be more urgent, 1-8, not 4): ");
        if (urgency < 1 || urgency > 8 || urgency == 4 || urgency >= payload->urgency) {
            rejectcommand("invalid escalation.");
            return;
        }
        commandlog.recordrecovery(payload, "Escalate Priority", 0, 0); payload->urgency = urgency;
        activateemergency(payload); reschedulearrival(payload);
        cout << payload->flightcode << " escalated to " << urgencylabel(urgency) << ".\n";
        commandlog.recordcommand(clocktick, "Escalate Priority", payload->flightcode);
    }
    void restorecorridor() {
        flight* payload = promptflight();
        if (payload == nullptr) return;
        if (payload->urgency != 3) {
            rejectcommand(payload->flightcode + " has no cyber alert.");
            return;
        }
        commandlog.recordrecovery(payload, "Counter Cyber", 15, 1);
        if (payload->blockedlink) {
            sectorgraph.connectzones(payload->disruptionstart, payload->disruptionend, payload->disruptionweight);
            payload->blockedlink = false;
            cout << "Corridor " << sectorgraph.zonename(payload->disruptionstart) << " - " << sectorgraph.zonename(payload->disruptionend)
                << " restored.\n";
        }
        cout << "Cyber attack by " << payload->adversary << " countered.\n"; payload->urgency = 9;
        payload->alarmtick = clocktick; payload->timewindow = urgencydeadline(9); awardreputation(15); handledemergencies++;
        reschedulearrival(payload); refreshtower(); commandlog.recordcommand(clocktick, "Counter Cyber Attack", payload->flightcode);
    }
    void revertcommand() {
        snapshot recovery;
        if (!commandlog.restoresnapshot(catalog.flightlookup, recovery)) {
            cout << "Nothing to undo this turn.\n";
            return;
        }
        flight* payload = catalog.flightlookup.locate(recovery.flightcode); reputation -= recovery.reputationdelta;
        handledemergencies -= recovery.handleddelta;
        if (recovery.operation == "Counter Cyber" && recovery.blockedlink && !payload->blockedlink) {
            sectorgraph.disconnectzones(payload->disruptionstart, payload->disruptionend); payload->blockedlink = true;
        }
        reschedulearrival(payload); refreshtower();
        cout << "Undo: " << recovery.operation << " on " << recovery.flightcode << " reverted. Credibility now "
            << reputation << ".\n";
        commandlog.recordcommand(clocktick, "Undo " + recovery.operation, recovery.flightcode);
        if (reputation <= 0) {
            reputation = 0; finishsession("Credibility reached zero");
        }
    }
    void printregistry() {
        catalog.printflightroster(); manifest.printorderedflights(); manifest.printprefixmatches("BB");
        catalog.flightlookup.printbucketstats(); commandlog.printcommandlog(5);
    }
    void comparetreeheights() {
        cout << "\nCurrent game trees: BST height = " << manifest.indexheight() << ",  AVL height = " << balancedindex.indexheight()
            << "\n";
        word sampleflight[15] = { "BB-101", "BB-102", "BB-103", "BB-104", "BB-105", "BB-106", "BB-107", "BB-108",
                         "BB-109", "BB-110", "BB-111", "BB-112", "BB-113", "BB-114", "BB-115" };
        flight* saved = new flight[15]; bstflight samplemanifest; avlflight sampleindex;
        for (int indexer = 0; indexer < 15; indexer++) {
            saved[indexer].flightcode = sampleflight[indexer]; samplemanifest.storeentry(&saved[indexer]); sampleindex.storeentry(&saved[indexer]);
        }
        cout << "Demo: 15 callsigns inserted in alphabetical order (BB-101 ... BB-115)\n";
        cout << formatcolumn("Tree", 8) << "Height\n";
        cout << formatcolumn("BST", 8) << samplemanifest.indexheight() << "   (degrades into a linked list)\n";
        cout << formatcolumn("AVL", 8) << sampleindex.indexheight() << "   (stays logarithmic)\n"; samplemanifest.resetindex();
        sampleindex.resetindex(); delete[] saved;
    }
    void runbreadthsweep() {
        int startingzone = promptzone(false, "Source sector number: ");
        if (startingzone == -1) return;
        scanner.sweepbreadthfirst(startingzone); scanner.printnearbyzones(sectorgraph.lookupzone("Control Tower"), 2);
        flightnode* treenode = catalog.firstflight();
        while (treenode != nullptr) {
            if (treenode->payload->urgency == 1)
                cout << "Tally: hostile " << treenode->payload->flightcode << " spotted at " << treenode->payload->zone
                << "\n";
            treenode = treenode->following;
        }
        commandlog.recordcommand(clocktick, "BFS Radar Sweep", sectorgraph.zonename(startingzone));
    }
    void rundepthsweep() {
        int startingzone = promptzone(false, "Source sector number: ");
        if (startingzone == -1) return;
        scanner.sweepdepthfirst(startingzone);
        cout << "Is Runway 27 reachable from Alpha Tree? "
            << (scanner.canreachzone("Alpha Tree", "Runway 27") ? "YES" : "NO (Runway 27 does not exist)")
            << "\n";
        missingflight* cursor = firstmissing;
        while (cursor != nullptr) {
            cout << "Path from " << cursor->missingcode << "'s last sector (" << cursor->previoussector
                << ") to Restricted Zone? "
                << (scanner.canreachzone(cursor->previoussector, "Restricted Zone") ? "YES" : "NO") << "\n";
            cursor = cursor->following;
        }
        commandlog.recordcommand(clocktick, "DFS Sector Traversal", sectorgraph.zonename(startingzone));
    }
    void locatemissing() {
        if (firstmissing == nullptr) {
            cout << "No missing flights right now.\n";
            return;
        }
        printmissingflights(); int selection = promptinteger("Choose missing flight number: ");
        missingflight* destinationzone = firstmissing;
        for (int indexer = 1; indexer < selection && destinationzone != nullptr; indexer++) destinationzone = destinationzone->following;
        if (selection < 1 || destinationzone == nullptr) {
            rejectcommand("invalid missing flight number.");
            return;
        }
        if (reputation < destinationzone->reputationfloor) {
            rejectcommand("credibility " + formatinteger(reputation) + " is below the required " +
                formatinteger(destinationzone->reputationfloor) + ".");
            return;
        }
        cout << "Running BFS from Control Tower to " << destinationzone->previoussector << "...\n";
        commandlog.recordcommand(clocktick, "Search Missing Flight", destinationzone->missingcode);
        if (!scanner.runmissingsearch(destinationzone->previoussector)) {
            cout << "No radar contact with " << destinationzone->missingcode << ". Sector unreachable.\n";
            return;
        }
        cout << "Located " << destinationzone->missingcode << "!\n"; awardreputation(20); handledemergencies++;
        word label = destinationzone->missingcode, zone = destinationzone->previoussector; stoptracking(destinationzone);
        if (zone == "Restricted Zone") {
            cout << "ALARM: " << label << " found inside the Restricted Zone! Treating as hijack.\n";
            flight* payload = new flight; payload->flightcode = label; payload->aircrafttype = "Unknown";
            payload->carrier = "Unknown"; payload->departurecity = "Unknown"; payload->arrivalcity = "Unknown";
            payload->occupants = 0; payload->fuelremaining = 10; payload->zone = zone; payload->landingstrip = picklandingstrip(true);
            payload->urgency = 2; payload->captain = "Unknown";
            if (!admitflight(payload)) delete payload;
        }
    }
    void shortestitinerary() {
        int startingzone = promptzone(false, "Source sector number: ");
        if (startingzone == -1) return;
        int landingstrip = promptzone(true, "Destination runway number: ");
        if (landingstrip == -1) return;
        route itinerary = navigator.planrunwayroute(startingzone, landingstrip); navigator.printitinerary(itinerary);
        commandlog.recordcommand(clocktick, "Find Fastest Route", sectorgraph.zonename(startingzone));
    }
    void runcoveragereport() {
        coveragemap.buildspanningtree(); coveragemap.printspanningtree(); coveragemap.checknetworklinks();
        commandlog.recordcommand(clocktick, "Minimum Radar Coverage", "-");
    }
    void executecommand(int selection) {
        switch (selection) {
        case 1:
            promptregistration();
            break;
        case 2:
            promptstaff();
            break;
        case 3:
            promptflightlookup();
            break;
        case 4:
            promptarrival(false);
            break;
        case 5:
            promptarrival(true);
            break;
        case 6:
            handlearrival();
            break;
        case 7:
            authorizearrival();
            break;
        case 8:
            divertflight();
            break;
        case 9:
            dispatchinterceptors();
            break;
        case 10:
            raiseurgency();
            break;
        case 11:
            restorecorridor();
            break;
        case 12:
            revertcommand();
            break;
        case 13:
            dispatch.printnormalarrivals(); dispatch.printurgentarrivals(); printmissingflights();
            break;
        case 14:
            catalog.printstaffroster();
            break;
        case 15:
            printregistry();
            break;
        case 16:
            sectorgraph.printconnections(); sectorgraph.printweightmatrix();
            break;
        case 17:
            runbreadthsweep();
            break;
        case 18:
            rundepthsweep();
            break;
        case 19:
            locatemissing();
            break;
        case 20:
            shortestitinerary();
            break;
        case 21:
            runcoveragereport();
            break;
        case 22:
            comparetreeheights();
            break;
        }
    }
    bool isinspection(int selection) {
        return selection == 13 || selection == 14 || selection == 15 || selection == 16 || selection == 22 || selection == 23 ||
            selection == 24;
    }
    void runturns() {
        while (!finished) {
            printradarstatus(); remainingactions = turnbudget; bool turnended = false;
            while (remainingactions > 0 && !turnended && !finished) {
                printcommandmenu();
                cout << "Tick " << clocktick << "/" << ticklimit << " | Actions left: " << remainingactions
                    << " | Credibility: " << reputation << "\n";
                int selection = promptinteger("Enter a menu number: ");
                if (selection < 1 || selection > 24) {
                    rejectcommand("invalid menu choice.");
                    continue;
                }
                if (selection == 23) {
                    turnended = true;
                    continue;
                }
                if (selection == 24) {
                    finishsession("CRO exited to main menu");
                    continue;
                }
                if (isinspection(selection)) {
                    executecommand(selection);
                    continue;
                }
                int duration = 1;
                if (towerimpaired && (selection == 7 || selection == 8 || selection == 20)) duration = 2;
                if (duration > remainingactions) {
                    cout << "Not enough actions left this turn (tower degraded: this costs 2).\n";
                    continue;
                }
                executecommand(selection); remainingactions -= duration;
            }
            if (finished) break;
            stepclock();
            if (!finished && clocktick >= ticklimit) {
                finished = true; victory = true;
            }
        }
        printmissionresult();
        scoreboard.appendresult(controllername, victory ? "WIN" : "LOSE", reputation, clocktick, accidents, takeovers, incursions);
    }
public:
    gameengine() : scanner(&sectorgraph), navigator(&sectorgraph), coveragemap(&sectorgraph) {
        firstmissing = nullptr; scenarios = nullptr; scenariocount = 0; ticklimit = 30; initialreputation = 100;
        turnbudget = 2; reputation = 100; remainingactions = 0; initializesession();
    }
    ~gameengine() {
        resetmissing();
        if (scenarios != nullptr) delete[] scenarios;
    }
    void startmission() {
        initializesession(); importrules();
        if (!scoreboard.importnetwork("airspace.txt", sectorgraph)) {
            cout << "Using built-in airspace.\n"; seedairspace();
        }
        int staffcount = scoreboard.importstaff("crew.txt", catalog);
        int aircraftcount = scoreboard.importaircraft("flights.txt", catalog);
        scenariocount = scoreboard.importscenario("scenario.txt", scenarios);
        cout << "Loaded " << aircraftcount << " flights, " << staffcount << " crew, " << sectorgraph.countzones()
            << " sectors/runways, " << scenariocount << " scenario events.\n";
        cout << "Rules: " << ticklimit << " ticks, starting credibility " << initialreputation << ", "
            << turnbudget << " actions per turn.\n";
        promptcontroller(); reputation = initialreputation; shufflearrivals(); activateimportedflights(); runturns();
    }
    void printrules() {
        cout << "\n";
        if (!scoreboard.showfile("rules.txt")) {
            cout << "max_ticks=30\nstart_credibility=100\nactions_per_turn=2\n"
                << "Win: survive all 30 ticks with no crash, hijack, cyber breach or war failure.\n"
                << "Lose: any crash, hijack, cyber breach, war failure or credibility 0.\n";
        }
    }
    void printabout() {
        cout << "\n";
        if (!scoreboard.showfile("about.txt"))
            cout << "MayDay-404: console ATC game built with custom data structures.\n";
    }
    void showresults() { scoreboard.printrankings(); }
};

// Main entry point

void printmainmenu() {
    cout << "\nMayDay-404 / Main menu\n";
    cout << "1) Start a game\n";
    cout << "2) View leaderboard\n"; cout << "3) About\n"; cout << "4) Rules\n"; cout << "5) Exit\n";
    cout << "\n";
}

int main() {
    srand((unsigned int)time(0)); gameengine simulation; bool active = true;
    while (active) {
        printmainmenu(); int selection = promptinteger("Select option: ");
        switch (selection) {
        case 1:
            simulation.startmission();
            break;
        case 2:
            simulation.showresults();
            break;
        case 3:
            simulation.printabout();
            break;
        case 4:
            simulation.printrules();
            break;
        case 5:
            cout << "Session closed. Goodbye, controller.\n"; active = false;
            break;
        default:
            cout << "Error / invalid choice, enter a number from 1 to 5.\n";
        }
    }
    return 0;
}
