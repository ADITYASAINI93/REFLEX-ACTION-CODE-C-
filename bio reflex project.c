#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// --- BIOLOGICAL CONSTANTS & STRUCTURES ---
#define MYELINATED_DELAY_PER_STEP 20
#define UNMYELINATED_DELAY_PER_STEP 75 // Added constant for slower C-fibers
#define SYNAPTIC_DELAY 5
#define VOLUNTARY_DECISION_TIME 800

// --- UTILITY FUNCTIONS ---

void delay(int milliseconds) {
    clock_t start_time = clock();
    long ticks_to_wait = (long)milliseconds * (CLOCKS_PER_SEC / 1000);
    while (clock() < start_time + ticks_to_wait);
}

// Updated to use the is_myelinated flag to switch delay constants
float calculate_transmission_time(int steps, int is_myelinated) {
    if (is_myelinated) {
        return (float)(steps * MYELINATED_DELAY_PER_STEP + steps * SYNAPTIC_DELAY) + (rand() % 15);
    } else {
        return (float)(steps * UNMYELINATED_DELAY_PER_STEP + steps * SYNAPTIC_DELAY) + (rand() % 30);
    }
}

// --- REFLEX ARC SIMULATION FUNCTIONS ---

// [STEP 1] Sensory Input (Detection)
void sensoryInput(const char *stimulus, const char *fiber) {
    printf("\n==================================================\n");
    printf("[STEP 1] SENSORY INPUT: STIMULUS DETECTION\n");
    printf("==================================================\n");
    printf("STIMULUS: %s\n", stimulus);
    printf("PRIORITY: **DANGER** detected. Response initiated.\n");
    printf("SPEED: %s fibers (Very Fast).\n", fiber);
    delay(200);
}

// [STEP 2] Neural Processing (Spinal Cord Decision)
void neuralProcessing(const char *reflex_type, const char *antagonist, int steps) {
    printf("\n==================================================\n");
    printf("[STEP 2] PROCESSING: UNCONSCIOUS DECISION\n");
    printf("==================================================\n");
    printf("LOCATION: Spinal Cord / Brainstem (NO higher brain).\n");
    printf("TYPE: **%s** (%d neuron connection)\n", reflex_type, steps);

    if (strcmp(reflex_type, "Monosynaptic") == 0) {
        printf("-> ROUTE: Direct Sensory -> Motor connection. **FASTEST** reflex.\n");
    } else if (strstr(reflex_type, "Crossed Extensor")) {
        printf("-> ROUTE: Complex Interneurons across spinal segments.\n");
        printf("-> BALANCE: Signal crosses (contralateral) to coordinate opposite leg.\n");
    } else {
        printf("-> ROUTE: Uses an INTERNEURON for coordination (Polysynaptic).\n");
        printf("-> COORD: Sends INHIBITORY signal to relax the antagonistic muscle: **%s**.\n", antagonist);
    }
    delay(200);
}

// [STEP 3] Motor Response (Action)
void motorResponse(const char *muscle, const char *action) {
    printf("\n==================================================\n");
    printf("[STEP 3] MOTOR OUTPUT: ACTION TAKEN\n");
    printf("==================================================\n");
    printf("TARGET MUSCLE: **%s**\n", muscle);
    printf("ACTION: **%s**\n", action);
    delay(200);
}


// [STEP 4] Conscious Pathway (Awareness and Voluntary Action)
void consciousPathway(const char *stimulus, float reflex_time, int voluntary_time_ms) {
    printf("\n\n####################################################\n");
    printf("  [STEP 4] CONSCIOUS PATHWAY: AWARENESS & VOLUNTARY RESPONSE\n");
    printf("####################################################\n");

    // Part A: Signal Ascends (Awareness)
    printf("1. AWARENESS (SLOW SIGNAL):\n");
    printf("   > Signal travels UP to the Somatosensory Cortex.\n");
    printf("   > The sensation '%s' is consciously felt.\n", stimulus);
    printf("   > AWARENESS TIME: Reflex Time (%.2f ms) + Delay (~1000 ms).\n", reflex_time);
    delay(1500);

    // Part B: Voluntary Decision and Action
    printf("\n2. VOLUNTARY RESPONSE (CONTROLLED):\n");
    printf("   > Motor Cortex sends a controlled command (e.g., move away).\n");
    printf("   > TOTAL VOLUNTARY TIME: **~%d milliseconds** (Much Slower).\n", (int)(reflex_time + 1000.0 + voluntary_time_ms));
    delay(voluntary_time_ms / 2);

    printf("KEY: Reflex acted BEFORE the brain could register consciousness!\n");
    printf("####################################################\n");
}


// Function to provide first aid suggestions based on severity
void firstAidSuggestion(int severity) {
    printf("\n\n----------------------------------------------------\n");
    printf("FIRST AID RECOMMENDATION (BASED ON INJURY SEVERITY)\n");
    printf("----------------------------------------------------\n");

    if (severity == 1) {
        printf("SEVERITY: 1st Degree Burn (Minor)\n");
        printf("CURE: Apply cool water (10 min). Cover with sterile dressing.\n");
    } else if (severity == 2) {
        printf("SEVERITY: 2nd Degree Burn (Blistering)\n");
        printf("CURE: Cool immediately. DO NOT burst blisters. Seek medical help.\n");
    } else if (severity == 3) {
        printf("SEVERITY: 3rd Degree Burn (Critical)\n");
        printf("CURE: CALL EMERGENCY (911). Do not apply water or remove stuck clothing.\n");
    }
    printf("----------------------------------------------------\n");
}

// Function to show consequences of prolonged contact
int prolongedExposure(const char *stimulus, int seconds) {
    printf("\n\n####################################################\n");
    printf("WARNING: PROLONGED EXPOSURE TEST (REFLEX OVERRIDDEN)\n");
    printf("####################################################\n");
    printf("Exposure Time: %d seconds.\n", seconds);

    // The consequence check is now based on the detected stimulus (which includes the fiber type)
    if(strstr(stimulus, "Heat")) {
        if(seconds <= 2) {
            printf("RESULT: Minor discomfort (1st Degree Burn).\n");
            return 1;
        }
        else if(seconds <= 8) {
            printf("RESULT: Painful blistering (2nd Degree Burn).\n");
            return 2;
        }
        else {
            printf("RESULT: CRITICAL TISSUE DESTRUCTION (3rd Degree Burn).\n");
            return 3;
        }
    }
    return 0;
}

// --- MAIN SIMULATION LOGIC ---

int main() {
    char choice;
    char subChoice; // New variable for secondary options
    srand(time(0));

    // Presentable Title Screen
    printf("==================================================\n");
    printf("        NEURAL REFLEX ARC SIMULATION PROJECT       \n");
    printf("==================================================\n");
    printf("Choose a highly protective reflex action:\n");
    printf("1. Hot Stove Touch (Polysynaptic Withdrawal)\n");
    printf("2. Doctor's Hammer Tap (Monosynaptic Knee-Jerk)\n");
    printf("3. Sudden Air Puff (Cranial Blink Reflex)\n");
    printf("4. Step on Sharp Object (Crossed Extensor Reflex)\n");
    printf("Enter your choice (1-4): ");
    if (scanf(" %c", &choice) != 1) return 0;

    // --- REFLEX SETUP VARIABLES ---
    const char *stimulusText = "", *effector = "", *antagonist = "", *action = "", *reflexType = "", *fiberType = "Myelinated A-delta";
    int steps = 0;
    float totalReflexTime = 0;
    int burnSeverity = 0;
    int voluntaryTime = VOLUNTARY_DECISION_TIME; // Base time for conscious decision
    int isMyelinatedFlag = 1; // Default to fast myelinated fibers
    float delayFactor = 1.0; // Multiplier for fine-tuning time based on sub-options

    // Set up the chosen scenario
    switch (choice) {
        case '1': // Hot Stove on Hand (Polysynaptic Withdrawal) - Heat Sensitivity
            printf("\n--- OPTION 1: HEAT SENSITIVITY ---\n");
            printf("  A. Hot plate (Sharp, sudden pain -> FAST A-delta fiber)\n");
            printf("  B. Warm water (Dull, lingering ache -> SLOW C fiber)\n");
            printf("  C. Numb hand (Decreased sensitivity -> INCREASED delay)\n");
            printf("Enter choice (A/B/C): ");
            if (scanf(" %c", &subChoice) != 1) return 0;

            if (subChoice == 'B' || subChoice == 'b') {
                stimulusText = "Warm, Lingering Heat (C Fiber)";
                fiberType = "Unmyelinated C";
                isMyelinatedFlag = 0; // Slower time calculation
            } else if (subChoice == 'C' || subChoice == 'c') {
                stimulusText = "Hot Plate with Numb Hand";
                fiberType = "Myelinated A-delta";
                delayFactor = 1.5; // Simulate delayed receptor activation
            } else {
                stimulusText = "Hot Plate (Sharp A-delta Fiber)";
                fiberType = "Myelinated A-delta";
            }
            effector = "Biceps Brachii (Flexor)";
            antagonist = "Triceps Brachii (Extensor)";
            action = "Hand withdraws quickly!";
            reflexType = "Polysynaptic";
            steps = 3;
            break;

        case '2': // Patellar Tap on Knee (Monosynaptic Stretch) - Hammer Intensity
            printf("\n--- OPTION 2: HAMMER INTENSITY & COGNITIVE STATE ---\n");
            printf("  A. Light tap (Normal intensity, ALERT subject)\n");
            printf("  B. Hard strike (High intensity -> Strong stimulus, faster response)\n");
            printf("  C. Light tap (Subject DISTRACTED/TIRED -> Delayed awareness)\n");
            printf("Enter choice (A/B/C): ");
            if (scanf(" %c", &subChoice) != 1) return 0;

            if (subChoice == 'B' || subChoice == 'b') {
                delayFactor = 0.8; // Strong stimulus overcomes synaptic threshold faster
                action = "Knee extension (leg kick) - **VERY VIGOROUS**!";
            } else if (subChoice == 'C' || subChoice == 'c') {
                voluntaryTime = VOLUNTARY_DECISION_TIME * 2; // Delayed conscious response
            }

            stimulusText = "Sudden Stretch of Patellar Tendon";
            effector = "Quadriceps (Extensor)";
            antagonist = "Hamstrings (Flexor)";
            action = "Knee extension (leg kick)!";
            reflexType = "Monosynaptic";
            fiberType = "Myelinated Ia";
            steps = 2;
            break;

        case '3': // Cranial Blink Reflex - Speed of Wind
            printf("\n--- OPTION 3: AIR/WIND SPEED ---\n");
            printf("  A. Gentle air puff (Standard stimulus)\n");
            printf("  B. Strong gust (High velocity -> faster receptor activation)\n");
            printf("  C. Extreme Glare/Light (Optic Nerve route - more complex steps)\n");
            printf("Enter choice (A/B/C): ");
            if (scanf(" %c", &subChoice) != 1) return 0;

            if (subChoice == 'B' || subChoice == 'b') {
                stimulusText = "Strong Wind Gust";
                delayFactor = 0.9; // Faster mechanical nerve stimulation
            } else if (subChoice == 'C' || subChoice == 'c') {
                stimulusText = "Extreme Glare/Light";
                steps = 4; // Slight increase for optic nerve integration
            } else {
                stimulusText = "Gentle Air Puff";
                steps = 3;
            }

            effector = "Orbicularis Oculi (Eyelid Muscle)";
            antagonist = "Levator Palpebrae Superioris";
            action = "Immediate and complete eyelid closure (Blink)!";
            reflexType = "Polysynaptic (Cranial)";
            fiberType = "Myelinated V/II";
            break;

        case '4': // Crossed Extensor Reflex - Sharpness Option
            printf("\n--- OPTION 4: SHARPNESS & BALANCE CHALLENGE ---\n");
            printf("  A. Dull tack (Slower receptor activation -> increased delay)\n");
            printf("  B. Razor shard (Immediate, high-intensity pain -> standard delay)\n");
            printf("  C. Razor shard on Icy ground (Critical balance challenge -> increased steps)\n");
            printf("Enter choice (A/B/C): ");
            if (scanf(" %c", &subChoice) != 1) return 0;

            if (subChoice == 'A' || subChoice == 'a') {
                stimulusText = "Dull Tack Puncture (Slow Nociceptor)";
                delayFactor = 1.2; // Slower initial receptor firing
            } else if (subChoice == 'C' || subChoice == 'c') {
                steps = 5; // Extra interneurons needed for stabilization
                action = "Injured foot withdraws AND Opposite leg violently extends for CRITICAL balance!";
                stimulusText = "Razor Shard on Icy Ground";
            } else {
                stimulusText = "Razor Shard Puncture (Fast Nociceptor)";
                delayFactor = 0.9; // Faster initial firing
            }

            effector = "Hamstrings (Injured Leg Flexor)";
            antagonist = "Quadriceps (Injured Leg Extensor)";
            reflexType = "Polysynaptic (Crossed Extensor)";
            fiberType = "Myelinated A-delta";
            break;

        default:
            printf("\nInvalid choice. Exiting simulation.\n");
            return 0;
    }

    // Apply delay factor to the calculated base time
    totalReflexTime = calculate_transmission_time(steps, isMyelinatedFlag) * delayFactor;

    // --- RUN SIMULATION STEPS ---
    sensoryInput(stimulusText, fiberType);
    neuralProcessing(reflexType, antagonist, steps);
    motorResponse(effector, action);
    consciousPathway(stimulusText, totalReflexTime, voluntaryTime);

    // --- FINAL PRESENTATION REPORT ---
    printf("\n\n####################################################\n");
    printf("             FINAL PRESENTATION REPORT             \n");
    printf("####################################################\n");
    printf("SCENARIO: %s\n", stimulusText);
    printf("----------------------------------------------------\n");
    printf("1. REFLEX TYPE: %s\n", reflexType);
    printf("2. NEURAL ROUTE: %d step pathway (Sensory -> %s -> Motor)\n",
           steps - 1, (steps == 2) ? "Motor Neuron" : "Interneuron");
    printf("3. CONDUCTION: %s\n", isMyelinatedFlag ? "MYELINATED (FAST)" : "UNMYELINATED (SLOW)");
    printf("4. CO-ACTION: **%s** contracts, **%s** relaxes.\n", effector, antagonist);
    printf("5. RESULT TIME:\n");
    printf("   > Unconscious Action (Reflex): **%.2f ms**\n", totalReflexTime);
    printf("   > Voluntary Action (Conscious): **~%d milliseconds**\n", (int)(totalReflexTime + 1000.0 + voluntaryTime));
    printf("####################################################\n");


    // --- CONSEQUENCE AND CURE CHECK ---
    if (choice == '1') {
        int seconds;
        printf("\nDISCUSSION: If the reflex FAILED (overridden), what happens?\n");
        printf("Enter hypothetical exposure time in seconds (e.g., 2, 8, or 15): ");
        if (scanf("%d", &seconds) == 1) {
            burnSeverity = prolongedExposure(stimulusText, seconds);
            if (burnSeverity > 0) {
                firstAidSuggestion(burnSeverity);
            }\
        }
    }

    return 0;
}
