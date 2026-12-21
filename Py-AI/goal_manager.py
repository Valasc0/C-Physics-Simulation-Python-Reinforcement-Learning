import json


class goalManager:
    def __init__(self):
        
        with open("Py-AI/goals/flip.json","r") as file:
            self.data = json.load(file)
        self.currentstage = 0    
    
    def getStage(self):
        if self.isFinished():
            return None
        else:
            return self.data["stages"][self.currentstage]
            
    def passStage(self):
        self.currentstage += 1

    def isFinished(self):
        return self.currentstage >= len(self.data["stages"]) 

    def reset(self):
        self.currentstage = 0


