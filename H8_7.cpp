#include <stdio.h>

int main() {
    int scores[] = {-27, 87, 34};
    int scores_len = sizeof(scores) / sizeof(scores[0]);

    updateStudentScore(scores, scores_len, 1, 5);
    
    for (int i=0; i<scores_len; i++)
    printf("%d ", scores[i]);
    return 0;
}
void updateStudentScore(int scores[], int scores_len, int student_index, int new_score){
    scores[student_index] = new_score;
}