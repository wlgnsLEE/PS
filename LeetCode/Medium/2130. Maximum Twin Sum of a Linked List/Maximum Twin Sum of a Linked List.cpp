/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
private:
    int getListSize(ListNode* head)
    {
        int listSize = 0;

        for(ListNode* cur = head; cur != nullptr; cur = cur->next)
            listSize++;

        return listSize;
    }
public:
    int pairSum(ListNode* head) {
        int n = getListSize(head);
        int half = (n/2);
        vector<int> twinSums(half, 0);
        ListNode *cur = head;

        for(int i = 0; i < half; i++, cur = cur->next)
            twinSums[i] += cur->val;

        for(int i = 0; i < half; i++, cur = cur->next)
            twinSums[(half-1)-i] += cur->val;

        sort(twinSums.begin(), twinSums.end());

        return twinSums[half-1];
    }
};