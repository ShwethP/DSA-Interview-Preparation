
#Q21 – Combination Sum

##Problem
    Given an array of positive integers and a target,
    find all unique combinations whose sum equals the target.Each candidate can be used unlimited times.

        Example : -Candidates : `{2, 3, 6, 7}` -
        Target : `7` - Output : `{2, 2, 3}`, `{7}`

    ##Core concept

    Unlike ordinary subsequences,
    candidates can be reused.

    At every index,
    we have two choices :

        1. * *Take : **Include the current candidate and stay at the same index.2. * *Not take : **Skip the current candidate and move to the next index.

                                                                                                 ##Code

```cpp void combinationSum(vector<int> &a, int index, int currentSum, int target, vector<int> &current)
{
    if (index == a.size())
    {
        if (currentSum == target)
        {
            for (int num : current)
                cout << num << " ";

            cout << endl;
        }
        return;
    }

    // Take
    if (currentSum + a[index] <= target)
    {
        current.push_back(a[index]);

        combinationSum(
            a, index, currentSum + a[index], target, current);

        current.pop_back();
    }

    // Not take
    combinationSum(
        a, index + 1, currentSum, target, current);
}
```

        ##Important observations

        - Same index on take allows unlimited reuse.- Next index on not take prevents selecting the skipped candidate later.- `pop_back()` restores the vector before exploring another branch.- The remaining target can also be tracked instead of `currentSum`.- Positive candidates ensure that repeatedly taking a candidate eventually exceeds the target.

                                                                                                                                                                                                                                                                    ##Complexity

                                                                                                                                                                                                                                                                        Let N be the number of candidates and
    T the target.

    The recursion explores possible combinations.Its time complexity is exponential in the worst case;
    the exact number of calls depends on the candidate values and target.Auxiliary recursion depth is O(T / minCandidate + N), assuming positive candidates.

                                                                                                                                   ##Special cases

                                                                                                                                   - No valid combination → empty result.- Target 0 → empty combination.- A candidate equal to target → that single - element combination is valid.
