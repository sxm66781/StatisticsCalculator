class StatisticsCalculator:
    def __init__(self, data):
        self.data = data

    def calculate_mean(self):
        if not self.data:
            return 0.0
        return sum(self.data) / len(self.data)

    def calculate_median(self):
        if not self.data:
            return 0.0
        nums = sorted(self.data)
        n = len(nums)
        if n % 2 == 0:
            return (nums[n//2 - 1] + nums[n//2]) / 2
        return nums[n//2]

    def calculate_mode(self):
        if not self.data:
            return [], 0
        nums = sorted(self.data)
        max_freq = 1
        count = 1
        for i in range(1, len(nums)):
            if nums[i] == nums[i - 1]:
                count += 1
                if count > max_freq:
                    max_freq = count
            else:
                count = 1
        modes = []
        count = 1
        for i in range(1, len(nums) + 1):
            if i < len(nums) and nums[i] == nums[i - 1]:
                count += 1
            else:
                if count == max_freq:
                    modes.append(nums[i - 1])
                count = 1
        return modes, max_freq

    def display_results(self):
        print("\n=== Statistics Calculator (Python - OOP) ===")
        print("Dataset:", " ".join(str(x) for x in self.data))
        print(f"Mean: {self.calculate_mean():.2f}")
        print(f"Median: {self.calculate_median():.2f}")
        modes, freq = self.calculate_mode()
        print(f"Mode(s) [frequency={freq}]:", " ".join(str(m) for m in modes))


if __name__ == "__main__":
    StatisticsCalculator([1,2,3,4,5,5,6,7,8,9]).display_results()
    StatisticsCalculator([10,20,20,30,30,40]).display_results()
    StatisticsCalculator([5,5,5,10,15,20]).display_results()
