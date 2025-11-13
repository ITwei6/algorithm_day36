vector<int> twoSum(vector<int>& nums, int target)
{
    unordered_map<int, int>hash;
    for (int cur = 0; cur < nums.size(); cur++)
    {
        //先去hash表中查看是否有target-nums[cur]的数
        int sec = target - nums[cur];
        if (hash.count(sec))
        {
            return { cur,hash[sec] };
        }
        //如果没有则将当前元素插入哈希表中
        hash[nums[cur]] = cur;
    }
    return {};
}
int main()
{
    //dp[i]表示的是从开始到i位置为结尾的所有和
    //创建一个dp表
    int m, n;
    cin >> m >> n;
    vector<int>nums(m);
    for (int i = 0; i < m; i++)
    {
        cin >> nums[i];
    }
    vector<long>dp(m + 1);
    //填表
    for (int i = 1; i <= m; i++)
    {
        dp[i] = dp[i - 1] + nums[i - 1];
    }
    int l, r;
    for (int i = 0; i < n; i++)
    {
        cin >> l >> r;
        cout << dp[r] - dp[l - 1] << endl;
    }
}
int thirdMax(vector<int>& nums)
{
    set<int> thirdmax;//有序的集合，并且是去重的
    for (auto& it : nums)
    {
        //不断往集合中插入，当插入超过三个时，就取出最小的的那个
        thirdmax.insert(it);
        if (thirdmax.size() > 3)thirdmax.erase(thirdmax.begin());
    }
    //等遍历完毕，如果集合中的个数小于三个，则直接返回最大值，如果有三个则返回第3大
    return thirdmax.size() == 3 ? *(thirdmax.begin()) : *(--thirdmax.end());
}
int minOperations(vector<int>& nums, int x)
{
    //只要能够找到连续的子数组值等于数组总和-x，并且把所有的连续子数组都找出来，比较最大的那个
    int sum = 0, t = 0, len = -1;
    for (auto& it : nums)sum += it;
    t = sum - x;
    if (x > sum)return -1;
    sum = 0;
    //滑动窗口
    for (int left = 0, right = 0; right < nums.size(); right++)
    {
        //入窗口
        sum += nums[right];
        //判断
        while (sum > t)
        {
            //出窗口
            sum -= nums[left];
            left++;
        }
        //更新结果
        if (sum == t)len = max(len, right - left + 1);
    }
    //没找到连续的子数组大小为t
    if (len == -1)return -1;
    return nums.size() - len;

}