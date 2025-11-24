#include <bits/stdc++.h>
using namespace std;

/*
 Text Justification
 Rules:
 1) Fill each line with as many words without exceeding maxWidth.
 2) Distribute spaces evenly between words.
 3) Left justify the last line or lines with one word.
*/

vector<string> fullJustify(vector<string>& words, int maxWidth) {
    vector<string> result;
    int n = words.size();
    int i = 0;

    while (i < n) {
        int lineLength = words[i].size();
        int j = i + 1;

        // Determine how many words fit in this line
        while (j < n && lineLength + 1 + (int)words[j].size() <= maxWidth) {
            lineLength += 1 + words[j].size();
            j++;
        }

        int gaps = j - i - 1; // space slots between words
        string line;

        // Case 1: Last line or only 1 word → left justified
        if (j == n || gaps == 0) {
            line = words[i];
            for (int k = i + 1; k < j; k++)
                line += " " + words[k];
            // Fill remaining spaces to match maxWidth
            line += string(maxWidth - line.size(), ' ');
        }
        // Case 2: Fully justify text
        else {
            int totalSpaces = maxWidth;
            for (int k = i; k < j; k++)
                totalSpaces -= words[k].size();

            int spacePerGap = totalSpaces / gaps;
            int extraSpaces = totalSpaces % gaps;

            line = "";
            for (int k = i; k < j - 1; k++) {
                line += words[k];
                line += string(spacePerGap + (extraSpaces > 0 ? 1 : 0), ' ');
                if (extraSpaces > 0) extraSpaces--;
            }
            line += words[j - 1];
        }

        result.push_back(line);
        i = j;
    }

    return result;
}

int main() {
    int maxWidth, n;
    cin >> maxWidth >> n;
    cin.ignore();

    vector<string> words(n);
    for (int i = 0; i < n; i++)
        cin >> words[i];

    vector<string> justified = fullJustify(words, maxWidth);

    for (auto &line : justified)
        cout << "|" << line << "|" << endl;

    return 0;
}
