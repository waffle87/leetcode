# 2086. Minimum Number of Food Buckets to Feed the Hamsters
class Solution:
    def minimumBuckets(self, hamsters: str) -> int:
        if "HHH" in f"H{hamsters}H":
            return -1
        return hamsters.count("H") - hamsters.count("H.H")


if __name__ == "__main__":
    obj = Solution()
    print(obj.minimumBuckets(hamsters="H..H"))
    print(obj.minimumBuckets(hamsters=".H.H."))
    print(obj.minimumBuckets(hamsters=".HHH."))
