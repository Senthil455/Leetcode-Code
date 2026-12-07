/*
 * 2086. Minimum Number of Food Buckets to Feed the Hamsters
 *
 * You are given a 0-indexed string hamsters where hamsters[i] is either:
 * 
 * 'H' indicating that there is a hamster at index i, or
 * '.' indicating that index i is empty.
 * You will add some number of food buckets at the empty indices in order to 
 * feed the hamsters. A hamster can be fed if there is at least one food bucket 
 * to its left or to its right. More formally, a hamster at index i can be fed 
 * if you place a food bucket at index i - 1 and/or at index i + 1.
 *
 * 
 * Return the minimum number of food buckets you should place at empty indices to 
 * feed all the hamsters or -1 if it is impossible to feed all of them.
 *
 * 1 <= hamsters.length <= 10^5
 * hamsters[i] is either'H' or '.'.
 */

int minimumBuckets(char* hamsters) {

    /*
     * Input:
     *  *hamsters
     */

    int ans = 0, len = strlen(hamsters);

    /* Check whether there are 3 consecutive hamsters */
    for (int i = 0; i < len - 2; i++) {
        if (hamsters[i] == 'H' && hamsters[i + 1] == 'H' && hamsters[i + 2] == 'H') {
            return -1;
        }
    }

    /* If possible, place a food bucket between the two hamsters */
    for (int i = 0; i < len - 2; ) {
        if (hamsters[i] == 'H' && hamsters[i + 1] == '.' && hamsters[i + 2] == 'H') {
            ans++;
            hamsters[i] = 'x';
            hamsters[i + 1] = 'x';
            hamsters[i + 2] = 'x';

            i += 3;
        }
        else {
            i++;
        }
    }

    /* Check and feed remaining hamsters */
    for (int i = 0; i < len; i++) {
        if (hamsters[i] == 'H') {

            if (i == 0) {
                if (i + 1 < len && hamsters[i + 1] == '.') {
                    ans++;
                }
                else {
                    return -1;
                }
            }
            else if (i == len - 1) {
                if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    ans++;
                }
                else {
                    return -1;
                }
            }
            else {
                if (hamsters[i - 1] == '.' || hamsters[i + 1] == '.') {
                    ans++;
                }
                else {
                    return -1;
                }
            }
        }
    }

    /*
     * Output:
     *  Return the minimum number of food buckets you should place at empty indices to 
     *  feed all the hamsters or -1 if it is impossible to feed all of them.
     */

    return ans;
}