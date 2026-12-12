# MIMIC-IV-Search-Engine
This program is a search engine for the MIMIC-IV database, which contains clinical data for thousands of anonymized patients admitted to the Beth Israel Deaconess Medical Center in Boston (Bennett et al. 2025).

## Build and Run Commands

To build the hashmap version:

    g++ -std=c++17 -O2 main_hashmap.cpp -o MIMICsearch

To build the sorted vector version:

    g++ -std=c++17 -O2 main_sortedvector.cpp -o MIMICsearch

To run the build:

    ./MIMICsearch

To generate benchmarking data:

    python data_generator.py <num_patients> <num_locations> <output_folder>

To run benchmarking tests:

    ./MIMICsearch <output_folder>

## Inputs

The MIMIC-IV sample input files for data can be found in the */data* directory.

### Example Test Cases:

Setup:

    Load data/MimicPatient.ndjson: Read 100 lines
    Created 100 patients
    Load data/MimicLocation.ndjson: Read 31 lines
    Created 31 locations
    Load data/MimicEncounter.ndjson: Read 275 lines
    Created 275 encounters; skipped 0
    Build time: 65.4971 ms

Test filtering by gender:

    Select from the following options: 
    1. Search by patient
    2. Search by location
    3. Search by encounter
    4. Print all patients
    5. Print all locations
    6. Search patients by gender
    0. Exit
    6
    Enter patient gender (female, male, other, unknown): female
    ==== Patient ID: 3bbb6aec-41a3-5825-b6cf-422832002f96 ====
    Gender: female
    Birth Date: 2070-10-12
    Number of Encounters: 1
    ==== Patient ID: 0a8eebfd-a352-522e-89f0-1d4a13abdebc ====
    Gender: female
    Birth Date: 2128-05-06
    Number of Encounters: 4
    ==== Patient ID: a5d4cb17-db8d-574b-bd88-71473088fd9a ====
    Gender: female
    Birth Date: 2145-08-05
    Number of Encounters: 12
    ==== Patient ID: fa5fbf9c-23e3-5ef3-9cfb-24d20a950314 ====
    Gender: female
    Birth Date: 2097-10-25
    Number of Encounters: 10
    ==== Patient ID: 91e0e410-0782-5478-90e0-1bedc3aa1525 ====
    Gender: female
    Birth Date: 2052-09-27
    Number of Encounters: 1
    ==== Patient ID: adde1635-3110-5e92-b9f0-7a6d845a1784 ====
    Gender: female
    Birth Date: 2079-03-10
    Number of Encounters: 10
    ==== Patient ID: 76202c51-1b9d-5cc2-a7bc-3dfb2ac3ab32 ====
    Gender: female
    Birth Date: 2055-10-08
    Number of Encounters: 2
    ==== Patient ID: b9a9ae7b-2455-59fe-938d-ce19ef360dd1 ====
    Gender: female
    Birth Date: 2067-09-07
    Number of Encounters: 3
    ==== Patient ID: cd462e42-c070-5235-ae76-c37733a451be ====
    Gender: female
    Birth Date: 2103-06-09
    Number of Encounters: 1
    ==== Patient ID: 7ec7078a-0593-5a99-9862-ebbff47fd1c5 ====
    Gender: female
    Birth Date: 2073-02-19
    Number of Encounters: 1
    ==== Patient ID: e1de99bc-3bc5-565e-9ee6-69675b9cc267 ====
    Gender: female
    Birth Date: 2075-07-14
    Number of Encounters: 7
    ==== Patient ID: 752d15e2-bd27-52ed-b055-ed79edb86aba ====
    Gender: female
    Birth Date: 2058-12-28
    Number of Encounters: 1
    ==== Patient ID: 53b0f2d8-24dc-5c82-903c-1bf98e510e96 ====
    Gender: female
    Birth Date: 2074-08-10
    Number of Encounters: 1
    ==== Patient ID: 27980ad8-77b7-5360-b211-bf4fac9c468c ====
    Gender: female
    Birth Date: 2055-10-29
    Number of Encounters: 3
    ==== Patient ID: a6e7e991-6801-5425-b435-4ca6b7decfcc ====
    Gender: female
    Birth Date: 2102-11-18
    Number of Encounters: 2
    ==== Patient ID: f3fc719c-f6e0-5c27-a18f-b4e5afaf279b ====
    Gender: female
    Birth Date: 2104-02-27
    Number of Encounters: 2
    ==== Patient ID: 807d2a03-9c57-55e3-a443-09fc8f1de866 ====
    Gender: female
    Birth Date: 2106-08-21
    Number of Encounters: 1
    ==== Patient ID: 8c3ba37b-ba80-576a-8028-5a58eccb6156 ====
    Gender: female
    Birth Date: 2119-06-15
    Number of Encounters: 1
    ==== Patient ID: 88fcbf73-7d80-52ae-8f11-ee73c71df69b ====
    Gender: female
    Birth Date: 2061-01-30
    Number of Encounters: 1
    ==== Patient ID: 74a2fd87-885b-5eca-9f8b-9141915dba51 ====
    Gender: female
    Birth Date: 2070-04-05
    Number of Encounters: 1
    ==== Patient ID: 2955c958-192a-50eb-b59d-23a29d7d374e ====
    Gender: female
    Birth Date: 2120-07-03
    Number of Encounters: 3
    ==== Patient ID: d378a59b-aa80-5bc5-812a-7d59b26e7df4 ====
    Gender: female
    Birth Date: 2069-07-01
    Number of Encounters: 1
    ==== Patient ID: aeda7084-be35-510e-b171-f00596aed99f ====
    Gender: female
    Birth Date: 2106-01-14
    Number of Encounters: 2
    ==== Patient ID: 28dcf33b-0c52-587f-83ad-2a3270976719 ====
    Gender: female
    Birth Date: 2083-04-10
    Number of Encounters: 5
    ==== Patient ID: 71a27b6b-5e41-509f-83a8-8f47e8fb8d78 ====
    Gender: female
    Birth Date: 2071-02-05
    Number of Encounters: 2
    ==== Patient ID: e5408569-9931-5afe-b62d-4175e6b44784 ====
    Gender: female
    Birth Date: 2062-02-12
    Number of Encounters: 1
    ==== Patient ID: 77e10fd0-6a1c-5547-a130-fae1341acf36 ====
    Gender: female
    Birth Date: 2062-06-05
    Number of Encounters: 7
    ==== Patient ID: 24450f28-a039-57d8-95c9-d7ba5508ecd4 ====
    Gender: female
    Birth Date: 2119-12-30
    Number of Encounters: 3
    ==== Patient ID: 73eac996-32e6-5b25-96fb-7d7414180af9 ====
    Gender: female
    Birth Date: 2094-07-30
    Number of Encounters: 3
    ==== Patient ID: 5f74c4bf-681e-5123-ab4d-225c72be4f9f ====
    Gender: female
    Birth Date: 2059-06-12
    Number of Encounters: 1
    ==== Patient ID: 4c9069e4-486b-53a6-8a49-b8520d49ef7e ====
    Gender: female
    Birth Date: 2064-04-11
    Number of Encounters: 1
    ==== Patient ID: 740b7686-fa6d-5574-9779-f17ed7661cbe ====
    Gender: female
    Birth Date: 2031-08-04
    Number of Encounters: 1
    ==== Patient ID: 8e77dd0b-932d-5790-9ba6-5c6df8434457 ====
    Gender: female
    Birth Date: 2092-10-30
    Number of Encounters: 10
    ==== Patient ID: e7e213ac-81c0-5c7f-8d57-81519132353e ====
    Gender: female
    Birth Date: 2058-08-16
    Number of Encounters: 2
    ==== Patient ID: 158f3a39-e3d7-5e7a-93aa-57af894aadd9 ====
    Gender: female
    Birth Date: 2104-10-28
    Number of Encounters: 1
    ==== Patient ID: f77a5b72-65fd-5b20-8cef-6b6be4791265 ====
    Gender: female
    Birth Date: 2084-04-05
    Number of Encounters: 6
    ==== Patient ID: dd773280-4157-5168-9481-3d29a5ff82d8 ====
    Gender: female
    Birth Date: 2084-11-30
    Number of Encounters: 1
    ==== Patient ID: 5ddeb201-5de6-5177-a116-fa82ce8ad2f2 ====
    Gender: female
    Birth Date: 2102-09-28
    Number of Encounters: 1
    ==== Patient ID: bc2a74ce-4069-5983-9423-1c175f7854d9 ====
    Gender: female
    Birth Date: 2108-06-19
    Number of Encounters: 3
    ==== Patient ID: 1bb918ba-e04e-5e7a-87ca-dbcbbb4c72c3 ====
    Gender: female
    Birth Date: 2105-02-17
    Number of Encounters: 2
    ==== Patient ID: e2beb281-c44f-579b-8211-a3749c549e92 ====
    Gender: female
    Birth Date: 2130-10-30
    Number of Encounters: 2
    ==== Patient ID: df756e08-6ea8-5d69-b918-67911945f827 ====
    Gender: female
    Birth Date: 2066-05-08
    Number of Encounters: 2
    ==== Patient ID: 91f25704-6153-5259-bdd7-2ca6478de14a ====
    Gender: female
    Birth Date: 2083-12-21
    Number of Encounters: 8
    Matching patients: 43
    Save results to patient_search_results_female.csv (replaces any existing file) [y/n]? y
    Results saved to patient_search_results_female.csv

Test searching by encounter ID:

    Select from the following options: 
    1. Search by patient
    2. Search by location
    3. Search by encounter
    4. Print all patients
    5. Print all locations
    6. Search patients by gender
    0. Exit
    3
    Enter encounter ID: 0eade521-5b02-50df-a02c-54f029bc0ba8
    Encounter found
    ==== Encounter ID: 0eade521-5b02-50df-a02c-54f029bc0ba8 ====
    Patient ID: fa5fbf9c-23e3-5ef3-9cfb-24d20a950314
    Gender: female
    Birth Date: 2097-10-25
    Number of Locations: 3
    ==== Location ID: 501cd59a-cd8a-5f98-8298-2ca9c897d59f ====
    Location Name: Emergency Department
    ==== Location ID: dcde0b27-37b5-5ef1-8d7e-85d608901e2b ====
    Location Name: Medical/Surgical Intensive Care Unit (MICU/SICU)
    ==== Location ID: 0fc2d23b-0e5b-5f91-8369-6d37301fea51 ====
    Location Name: Medicine

Test an invalid location:

    Select from the following options: 
    1. Search by patient
    2. Search by location
    3. Search by encounter
    4. Print all patients
    5. Print all locations
    6. Search patients by gender
    0. Exit
    2
    Enter location ID: invalid
    Location not found

Test an incorrect command:

    Select from the following options: 
    1. Search by patient
    2. Search by location
    3. Search by encounter
    4. Print all patients
    5. Print all locations
    6. Search patients by gender
    0. Exit
    12
    Invalid command.

## Experimental Results

Let P be the number of patients (lines in the patient file), L the number of locations (lines in the location file), E the number of encounters (lines in the encounter file), and K the total number of location references across all encounters (the sum of each encounter’s location list lengths). For binary search, n is the number of items in the sorted vector being searched (P for patients, L for locations). We assume that the character length of each line in the data files is bounded, so parsing one line takes O(1) time. Hash map lookups take O(1) time on average.

The theoretical time complexity for the hash map was calculated to be O(P + L + E + K) on average. The theoretical time complexity for the sorted vectors was calculated to be O(P log P + L log L + E log P + K log L), with an additional O(log n) for searching patients or locations by ID. The theoretical space complexity for both algorithms was calculated to be O(P + L + E + K).

We tested three different data sizes, small, medium, and large, on both our algorithms to measure time and memory usage. We added a timer that starts when the graph begins building, and ends when the graph is finished. We then measured the time it took to build the graph with each data size for each algorithm 10 times each and took the average, which is reported in Table 1. These measurements were conducted on a macOS Tahoe 26.5.1 with an Apple M2 chip and 8 GB memory. The compiler was Apple clang version 14.0.3 (clang-1403.0.22.14.1).

 * *data_small:* 1,000 patients, 100 locations, 2,915 encounters.
 * *data_medium:* 10,000 patients, 300 locations, 29,838 encounters.
 * *data_large:* 100,000 patients, 1,000 locations, 299,402 encounters.

| | Approach 1: Hash Map | Approach 2: Sorted Vector |
| --- | --- | --- |
| **Small** | 11.0147 ms // 3.98 MB | 14.2331 ms // 3.86 MB |
| **Medium** | 108.177 ms // 23.45 MB | 148.087 ms // 22.49 MB |
| **Large** | 1079.62 ms // 226.42 MB | 1578.31 ms // 216.21 MB |

## Current Status

LAST UPDATED: **30 November 2026**

### Work History

The team mostly worked on the main branch, although a feature branch was created for the ability to filter patients by fields beyond ID (in this case, gender). A pull request was created and approved for merging the feature branch into the main branch. Team members communicated with each other when they pulled code, when they were working, what they modified, and when they pushed their updates.

**Relevant Commits from Iteration 4:**

 * **Piper:** Implement second algorithm; implement benchmarking code
   * cb9c6a27bf820f7d51c74a3da44b653956692b66
   * 6042e9701280e84b170e5105e465ebcf06f1b657
   * ab133bbe72eeb52e1c8bc0e844f730706c8a3ad0
   * b748e88e2ca77e5029fbb56443de3b50f96936e9
   * 4f961640c9d9746453de3b28317d8eb69d35c99f
 * **Caroline:** Fix location/encounter print bug; implement search by location ID and encounter ID; oversee pull request for gender filtering and saving as .csv
   * 63814c908e20f81c26122ece202db1e7900630a2
   * 506964bbabf79203d039b5bd35629a6434b50a9b
   * bf900dec029a1f086f2bfc9c22c4d11f79df0870
   * c18b42ef9f183d82ad504c88b6505a9b95a2088d
   * 5d7e3fd31c3ab6bd37684b1d4ca5b353c00ec43f
 * **Kaycie:** Search patients by gender; save results as .csv file
    * e64f92701990c6ba4e5ad4b9a3f6f4ed069f9ebb

**Relevant Commits from Iteration 3:**

 * **Piper:** Load patients, locations, and encounters from MIMIC-IV FHIR; build graph
   * 1b004241667c878db3b573ad3fb127d65edf8ae7
   * e624e957c0a914d6ebe3eaa4772353b936ea4c6c
   * c68d77ede3002d6d61eacdfe0e90dc38ea580355
 * **Caroline:** Classes and file I/O functions; main flow of control loop, print functions, and search by patient ID
   * 1e416ce29f616af499d38c48da95dae3af84fd3f
   * 25cc628a10035b8d47323c832e1c448647b72ade

### Program Functionality Summary

The program can read and store data from the MIMIC-IV dataset in a graph. The *searchPatient* function can take in a patient ID fron the user and return all relevant information associated with that patient, including information regarding their medical encounters and the locations of the encounters. The *searchLocation* and *searchEncounter* functions do the same thing with location and encounter, respectively. The *searchPatientsByGender* function, in *main_hashmap.cpp*, can filter patients by gender. The *saveToFile* helper function, also in *main_hashmap.cpp*, can save the results of a filtering query into a .csv file. 

### Known Limitations

The scope of the data is quite large, so we have limited ourselves to three data sources: Patient, Location, and Encounter. Future work may include expanding to other data types, and expanding the fields able to be filtered on for patients.

## Acknowledgements and Citations

 * Bennett, A., Ulrich, H., Wiedekopf, J., Szul, P., Grimes, J., & Johnson, A. (2025). MIMIC-IV Clinical Database Demo on FHIR (version 2.1.0). PhysioNet. RRID:SCR_007345.

 * Bennett AM, Ulrich H, van Damme P, Wiedekopf J, Johnson AE. MIMIC-IV on FHIR: converting a decade of in-patient data into an exchangeable, interoperable format. Journal of the American Medical Informatics Association. 2023 Apr 1;30(4):718-25. https://doi.org/10.1093/jamia/ocad002

* Pollard, T., Moody, B. E., Lehman, L., Gow, B., Fernandes, C., Xie, C., Johnson, A., Mark, R. G., & Heldt, T. (2026). PhysioNet as a global platform for biomedical research. Nature Health. https://doi.org/10.1038/s44360-026-00096-z. Available from: https://pmc.ncbi.nlm.nih.gov/articles/PMC13641116/

* nlohmann::json library, https://github.com/nlohmann/json