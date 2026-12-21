import math


class Reward:

    def __init__(self):
        self.previous_distance = None

    def calculateDistance(self, states, target_angles):

        distance = 0

        for i, target in enumerate(target_angles):

            current_angle = states[i * 3 + 2]

            difference = abs(
                (current_angle - target + math.pi) % (2 * math.pi) - math.pi
            )

            distance += difference

        return distance

    def isStageComplete(self, states, stage):

        for i, target in enumerate(stage["angles"]):

            current_angle = states[i * 3 + 2]

            difference = abs(
                (current_angle - target + math.pi) % (2 * math.pi) - math.pi
            )

            if difference > stage["tolerance"]:
                return False

        return True

    def calculateReward(self, states, stage):

        distance = self.calculateDistance(
            states,
            stage["angles"]
        )

        if self.previous_distance is None:
            reward = 0
        else:
            reward = (self.previous_distance - distance) * 2

        self.previous_distance = distance

        complete = self.isStageComplete(states, stage)

        if complete:
            reward += 10

        return reward, complete

    def reset(self):
        self.previous_distance = None