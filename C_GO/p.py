class Solution:
    def firstStableIndex(self, nums: list[int], k: int) -> int:
        mini=[]
        maxi=[]
        mx=float('-inf')
        mn=float('inf')
        index=[-1]*len(nums)
        for i in range(len(nums)):
            mx=max(mx,nums[i])
            maxi.append(mx)
        
        for i in range(len(nums)-1,-1,-1):
            mn=min(mn,nums[i])
            mini.append(mn)

        mini.reverse()
        print(maxi,mini) 
        mn=float('inf')
        index=-1
        for i in range(len(nums)):
            if (maxi[i]-mini[i])<mn and (maxi[i]-mini[i])<=k:
                mn=maxi[i]-mini[i]
                index=i
                break
        return index



sol=Solution()
print(sol.firstStableIndex([6,1,4],5))