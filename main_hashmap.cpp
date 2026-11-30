#include "graph.h"
#include <chrono>
#include <fstream>

// searchPatient helper function
// Inputs: patients (unordered_map<string, Patient *>)
// Takes user input for patient ID and searches for patient in patients map
// If patient is found, prints patient info
void searchPatient(unordered_map<string, Patient *> &patients)
{
    string id;
    cout << "Enter patient ID: ";
    cin >> id;
    if (patients.find(id) != patients.end())
    {
        cout << "Patient found" << endl;
        Patient *p = patients[id];
        p->printAllPatientInfo();
    }
    else
    {
        cout << "Patient not found" << endl;
    }
}

// searchLocation helper function
// Inputs: locations (unordered_map<string, Location *>)
// Takes user input for location ID and searches for location in locations map
// If location is found, prints location info
void searchLocation(unordered_map<string, Location *> &locations)
{
    string id;
    cout << "Enter location ID: ";
    cin >> id;
    if (locations.find(id) != locations.end())
    {
        cout << "Location found" << endl;
        Location *l = locations[id];
        l->printAllLocationInfo();
    }
    else
    {
        cout << "Location not found" << endl;
    }
}

// searchEncounter helper function
// Inputs: encounters (vector<Encounter *>)
// Takes user input for encounter ID and searches for encounter in encounters vector
// If encounter is found, prints encounter info
void searchEncounter(vector<Encounter *> &encounters)
{
    string id;
    cout << "Enter encounter ID: ";
    cin >> id;
    for (Encounter *e : encounters)
    {
        if (e->getId() == id)
        {
            cout << "Encounter found" << endl;
            e->printAllEncounterInfo();
            return;
        }
    }
    cout << "Encounter not found" << endl;
}

// writeCsvField helper function
// Inputs: output (ostream), value (string)
// Writes string to output ostream, handling double quotes
void writeCsvField(ostream &output, const string &value)
{
    output << '"';
    for (char character : value)
    {
        if (character == '"')
        {
            output << '"';
        }
        output << character;
    }
    output << '"';
}

// savePatientResults helper function
// Inputs: matches (vector<Patient *>), filename (string)
// Outputs: boolean
// Writes patient search results to file at filename in CSV format
// Returns true if the results were saved successfully, false otherwise
bool savePatientResults(const vector<Patient *> &matches, const string &filename)
{
    ofstream output(filename);
    if (!output)
    {
        return false;
    }

    output << "patient_id,gender,birth_date,encounter_count\n";

    for (Patient *p : matches)
    {
        writeCsvField(output, p->getId());
        output << ',';
        writeCsvField(output, p->getGender());
        output << ',';
        writeCsvField(output, p->getBirthDate());
        output << ',' << p->getEncounterCount() << '\n';
    }

    output.close();
    return static_cast<bool>(output);
}

// saveToFile helper function
// Inputs: matches (vector<Patient *>), field (string)
// Calls helper function savePatientResults on matches, with filename based on field
void saveToFile(const vector<Patient *> &matches, const string field)
{
    const string filename = "patient_search_results_" + field + ".csv";
    cout << "Save results to " << filename
         << " (replaces any existing file) [y/n]? ";

    string answer;
    if (cin >> answer && (answer == "y" || answer == "Y"))
    {
        if (savePatientResults(matches, filename))
        {
            cout << "Results saved to " << filename << endl;
        }
        else
        {
            cout << "Could not save results to " << filename << endl;
        }
    }
}

// searchPatientsByGender helper function
// Inputs: patients (unordered_map<string, Patient *>)
// Takes user input for patient gender and searches for patients in patients map
// For all patients that are found, prints patient info
// Calls helper function saveToFile on resulting matches
void searchPatientsByGender(unordered_map<string, Patient *> &patients)
{
    string gender;
    cout << "Enter patient gender (female, male, other, unknown): ";
    if (!(cin >> gender))
    {
        return;
    }

    vector<Patient *> matches;
    for (const auto &entry : patients)
    {
        Patient *p = entry.second;
        if (p->getGender() == gender)
        {
            p->printAbbreviatedPatientInfo();
            matches.push_back(p);
        }
    }

    if (matches.empty())
    {
        cout << "No patients found for that gender." << endl;
        return;
    }

    cout << "Matching patients: " << matches.size() << endl;

    saveToFile(matches, gender);
}


// main function
int main(int argc, char *argv[])
{
    // if a folder is given (e.g. ./program_hashmap data_small), run in benchmark mode
    string folder = "data";
    bool benchmark = false;
    if (argc > 1)
    {
        folder = argv[1];
        benchmark = true;
    }

    auto start = chrono::steady_clock::now(); // start timer

    // ---------------- PATIENT OBJECTS ----------------
    // turns each line in Patient data into a Patient object
    vector<string> patientLines = loadFile(folder + "/MimicPatient.ndjson");
    unordered_map<string, Patient *> patients;
    for (string line : patientLines)
    {
        json j = json::parse(line);
        string id = j["id"];
        string gender = j.value("gender", "unknown");
        string birthDate = j.value("birthDate", "unknown");
        // TO DO: add fields for name, ethnicity, HispanicLatino, maritalStatus
        patients[id] = new Patient(id, gender, birthDate);
    }
    cout << "Created " << patients.size() << " patients" << endl;

    // ---------------- LOCATION OBJECTS ----------------
    // turns each line in Location data into a Location object
    vector<string> locationLines = loadFile(folder + "/MimicLocation.ndjson");
    unordered_map<string, Location *> locations;
    for (string line : locationLines)
    {
        json j = json::parse(line);
        string id = j["id"];
        string name = j.value("name", "unknown");
        locations[id] = new Location(id, name);
    }
    cout << "Created " << locations.size() << " locations" << endl;

    // ---------------- ENCOUNTER OBEJECTS  ----------------
    // for each line in Encounter data, build one Encounter object
    // then connect it to its patient and its locations
    vector<string> encounterLines = loadFile(folder + "/MimicEncounter.ndjson");
    vector<Encounter *> encounters;
    int skipped = 0;
    for (string line : encounterLines)
    {
        json j = json::parse(line);
        string id = j["id"];

        // get patient ID (after the /)
        string ref = j["subject"]["reference"];
        string patientId = ref.substr(ref.find('/') + 1);

        // skip this encounter if its patient isn't in map
        if (patients.find(patientId) == patients.end())
        {
            skipped++;
            continue;
        }
        Patient *p = patients[patientId]; // gets patient out of map

        // create encounter and connect it to its patient
        Encounter *e = new Encounter(id, p);
        p->addEncounter(e);

        // connect encounter to each of its locations
        if (j.contains("location"))
        {
            for (auto loc : j["location"])
            {
                string locRef = loc["location"]["reference"];
                string locId = locRef.substr(locRef.find('/') + 1);
                if (locations.find(locId) != locations.end())
                {
                    e->addLocation(locations[locId]);
                    locations[locId]->addEncounter(e);
                }
            }
        }
        encounters.push_back(e);
    }
    cout << "Created " << encounters.size() << " encounters; skipped " << skipped << endl;
    // end timer
    auto end = chrono::steady_clock::now(); // stop timer
    double ms = chrono::duration<double, milli>(end - start).count();
    cout << "Build time: " << ms << " ms" << endl;

    // in benchmark mode, exit instead of showing the menu
    if (benchmark)
    {
        return 0;
    }

    // main program loop
    bool running = true;
    while (running)
    {
        cout << "Select from the following options: " << endl;
        cout << "1. Search by patient" << endl;
        cout << "2. Search by location" << endl;
        cout << "3. Search by encounter" << endl;
        cout << "4. Print all patients" << endl;
        cout << "5. Print all locations" << endl;
        cout << "6. Search patients by gender" << endl;
        cout << "0. Exit" << endl;
        int command;
        cin >> command;
        switch (command)
        {
        case 1:
            searchPatient(patients);
            break;
        case 2:
            searchLocation(locations);
            break;
        case 3:
            searchEncounter(encounters);
            break;
        case 4:
            for (auto pair : patients)
            {
                Patient *p = pair.second;
                p->printAbbreviatedPatientInfo();
            }
            break;
        case 5:
            for (auto pair : locations)
            {
                Location *l = pair.second;
                l->printAbbreviatedLocationInfo();
            }
            break;
        case 6:
            searchPatientsByGender(patients);
            break;
        case 0:
            cout << "Exiting program." << endl;
            running = false;
            break;
        default:
            cout << "Invalid command." << endl;
        }
    }

    return 0;
}
