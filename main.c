/* ============================================================
 *  Simple CGPA Calculator
 *  Author  : [Gimhan Disanayaka]
 *  Version : 1.0.0
 *  File    : main.c
 *
 *  Description:
 *      A console-based CGPA calculator that computes a
 *      student's Cumulative Grade Point Average using the
 *      standard weighted formula:
 *
 *          CGPA = Σ(Subject GPA × Credits) / Total Credits
 *
 *  Build:
 *      gcc -o cgpa_calculator main.c
 *      ./cgpa_calculator
 * ============================================================ */

#include <stdio.h>
#include <string.h>

/* ─────────────────────────────────────────────
 *  CONSTANTS
 *  Centralise limits here so they are easy to
 *  adjust without hunting through the code.
 * ───────────────────────────────────────────── */
#define MAX_SUBJECTS     20
#define MAX_NAME_LENGTH  60
#define MIN_GPA          0.00f
#define MAX_GPA          4.00f
#define MIN_CREDITS      1

/* ─────────────────────────────────────────────
 *  DATA STRUCTURE
 *  One struct per subject keeps related data
 *  neatly bundled together.
 * ───────────────────────────────────────────── */
typedef struct {
    char  name[MAX_NAME_LENGTH]; /* Subject name              */
    int   credits;               /* Credit hours for subject  */
    float gpa;                   /* Grade point for subject   */
} Subject;

/* ─────────────────────────────────────────────
 *  FUNCTION PROTOTYPES
 *  Declared before main() for readability.
 * ───────────────────────────────────────────── */
void  printBanner(void);
void  printDivider(void);
void  printThinDivider(void);
int   getSubjectCount(void);
void  getSubjectDetails(Subject *subject, int index);
float calculateCGPA(const Subject subjects[], int count, int *totalCredits);
void  printSummaryTable(const Subject subjects[], int count);
void  printResult(float cgpa, int totalCredits);
void  printGradeRemark(float cgpa);
void  clearInputBuffer(void);

/* ==============================================================
 *  MAIN
 *  Orchestrates the program flow:
 *    1. Display welcome banner
 *    2. Collect input
 *    3. Calculate CGPA
 *    4. Display results
 * ============================================================== */
int main(void)
{
    Subject subjects[MAX_SUBJECTS]; /* Array to hold all subject data */
    int     subjectCount  = 0;
    int     totalCredits  = 0;
    float   cgpa          = 0.0f;

    /* ── Step 1: Welcome the user ── */
    printBanner();

    /* ── Step 2: Ask how many subjects ── */
    subjectCount = getSubjectCount();

    /* ── Step 3: Collect details for each subject ── */
    printf("\n  Enter details for each subject below.\n");
    printDivider();

    for (int i = 0; i < subjectCount; i++) {
        getSubjectDetails(&subjects[i], i + 1);
    }

    /* ── Step 4: Compute the CGPA ── */
    cgpa = calculateCGPA(subjects, subjectCount, &totalCredits);

    /* ── Step 5: Display the summary table and final result ── */
    printSummaryTable(subjects, subjectCount);
    printResult(cgpa, totalCredits);

    return 0;
}

/* ==============================================================
 *  printBanner
 *  Displays the application header / welcome screen.
 * ============================================================== */
void printBanner(void)
{
    printDivider();
    printf("  %-44s\n", "");
    printf("       SIMPLE CGPA CALCULATOR v1.0\n");
    printf("       For University Students\n");
    printf("  %-44s\n", "");
    printDivider();
    printf("  Welcome! This tool calculates your CGPA\n");
    printf("  using the standard weighted GPA formula.\n");
    printDivider();
}

/* ==============================================================
 *  printDivider / printThinDivider
 *  Reusable decorative separators for clean UI sections.
 * ============================================================== */
void printDivider(void)
{
    printf("  ==============================================\n");
}

void printThinDivider(void)
{
    printf("  ----------------------------------------------\n");
}

/* ==============================================================
 *  clearInputBuffer
 *  Flushes leftover characters from stdin (e.g., the '\n' left
 *  after scanf reads an integer) to prevent skipped inputs.
 * ============================================================== */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

/* ==============================================================
 *  getSubjectCount
 *  Prompts the user for the number of subjects and validates
 *  that the value is within the acceptable range [1, MAX_SUBJECTS].
 *
 *  Returns: validated integer subject count.
 * ============================================================== */
int getSubjectCount(void)
{
    int count = 0;

    printf("\n  How many subjects do you want to calculate?\n");
    printf("  (Enter a number between 1 and %d)\n\n", MAX_SUBJECTS);

    do {
        printf("  Number of subjects: ");
        if (scanf("%d", &count) != 1) {
            /* Handle non-integer input gracefully */
            printf("  [!] Invalid input. Please enter a whole number.\n");
            clearInputBuffer();
            count = 0; /* Reset to re-trigger the loop */
            continue;
        }
        clearInputBuffer();

        if (count < 1 || count > MAX_SUBJECTS) {
            printf("  [!] Please enter a number between 1 and %d.\n",
                   MAX_SUBJECTS);
        }
    } while (count < 1 || count > MAX_SUBJECTS);

    return count;
}

/* ==============================================================
 *  getSubjectDetails
 *  Collects and validates the name, credits, and GPA for one
 *  subject. Writes validated data into the provided Subject pointer.
 *
 *  Parameters:
 *    subject – pointer to the Subject struct to populate.
 *    index   – 1-based subject number, used for display only.
 * ============================================================== */
void getSubjectDetails(Subject *subject, int index)
{
    printf("\n  [ Subject %d ]\n", index);
    printThinDivider();

    /* ── Subject Name ── */
    printf("  Subject Name    : ");
    fgets(subject->name, MAX_NAME_LENGTH, stdin);

    /* Strip the trailing newline that fgets captures */
    subject->name[strcspn(subject->name, "\n")] = '\0';

    /* Default name if user presses Enter without typing */
    if (strlen(subject->name) == 0) {
        snprintf(subject->name, MAX_NAME_LENGTH, "Subject %d", index);
    }

    /* ── Credit Hours (must be >= MIN_CREDITS) ── */
    do {
        printf("  Credit Hours    : ");
        if (scanf("%d", &subject->credits) != 1) {
            printf("  [!] Invalid input. Enter a positive integer.\n");
            clearInputBuffer();
            subject->credits = 0;
            continue;
        }
        clearInputBuffer();

        if (subject->credits < MIN_CREDITS) {
            printf("  [!] Credits must be at least %d.\n", MIN_CREDITS);
        }
    } while (subject->credits < MIN_CREDITS);

    /* ── Grade Point (must be between MIN_GPA and MAX_GPA) ── */
    do {
        printf("  Grade Point     : ");
        if (scanf("%f", &subject->gpa) != 1) {
            printf("  [!] Invalid input. Enter a decimal value (e.g. 3.50).\n");
            clearInputBuffer();
            subject->gpa = -1.0f;
            continue;
        }
        clearInputBuffer();

        if (subject->gpa < MIN_GPA || subject->gpa > MAX_GPA) {
            printf("  [!] GPA must be between %.2f and %.2f.\n",
                   MIN_GPA, MAX_GPA);
        }
    } while (subject->gpa < MIN_GPA || subject->gpa > MAX_GPA);
}

/* ==============================================================
 *  calculateCGPA
 *  Applies the standard weighted CGPA formula:
 *
 *      CGPA = Σ(GPA_i × Credits_i) / Σ Credits_i
 *
 *  Also writes the total credit count to *totalCredits so the
 *  caller can display it without a second pass.
 *
 *  Parameters:
 *    subjects     – array of Subject structs (read-only).
 *    count        – number of subjects in the array.
 *    totalCredits – output pointer for total registered credits.
 *
 *  Returns: computed CGPA, or 0.0 if total credits is zero
 *           (guards against division-by-zero).
 * ============================================================== */
float calculateCGPA(const Subject subjects[], int count, int *totalCredits)
{
    float weightedSum = 0.0f;
    *totalCredits = 0;

    for (int i = 0; i < count; i++) {
        weightedSum   += subjects[i].gpa * (float)subjects[i].credits;
        *totalCredits += subjects[i].credits;
    }

    /* ── Division-by-Zero Guard ── */
    if (*totalCredits == 0) {
        printf("\n  [!] Error: Total credits is zero. Cannot compute CGPA.\n");
        return 0.0f;
    }

    return weightedSum / (float)(*totalCredits);
}

/* ==============================================================
 *  printSummaryTable
 *  Renders a formatted table of all entered subjects so the
 *  user can review their input before seeing the final result.
 * ============================================================== */
void printSummaryTable(const Subject subjects[], int count)
{
    printf("\n");
    printDivider();
    printf("  %-28s %7s %6s\n", "  SUBJECT SUMMARY", "CREDITS", "GPA");
    printThinDivider();

    for (int i = 0; i < count; i++) {
        /* Truncate long names to keep the table aligned */
        char displayName[29];
        strncpy(displayName, subjects[i].name, 28);
        displayName[28] = '\0';

        printf("  %-28s %7d %6.2f\n",
               displayName,
               subjects[i].credits,
               subjects[i].gpa);
    }

    printDivider();
}

/* ==============================================================
 *  printResult
 *  Displays the final CGPA result and total credits in a
 *  highlighted block, then shows a descriptive grade remark.
 * ============================================================== */
void printResult(float cgpa, int totalCredits)
{
    printf("\n");
    printDivider();
    printf("  %-30s %14d\n", "  Total Registered Credits:", totalCredits);
    printThinDivider();
    printf("  %-30s %14.2f\n", "  Your CGPA:", cgpa);
    printDivider();

    printGradeRemark(cgpa);

    printDivider();
    printf("  Thank you for using the CGPA Calculator!\n");
    printDivider();
    printf("\n");
}

/* ==============================================================
 *  printGradeRemark
 *  Maps the computed CGPA to a descriptive academic standing
 *  remark, giving the student contextual feedback.
 * ============================================================== */
void printGradeRemark(float cgpa)
{
    printf("  Academic Standing : ");

    if (cgpa >= 3.70f) {
        printf("First Class Honours  (Excellent)\n");
    } else if (cgpa >= 3.30f) {
        printf("Second Upper Honours (Very Good)\n");
    } else if (cgpa >= 3.00f) {
        printf("Second Lower Honours (Good)\n");
    } else if (cgpa >= 2.00f) {
        printf("Pass                 (Satisfactory)\n");
    } else {
        printf("Below Pass           (Needs Improvement)\n");
    }
}
