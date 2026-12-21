from model import Actor,Critic
import torch
import copy
import random
from collections import deque

class SACAgent():
    def __init__(self):
        
        self.Actor = Actor()

        self.Critic1 = Critic()
        self.Critic2 = Critic()

        self.TargetCritic1 = copy.deepcopy(self.Critic1)
        self.TargetCritic2 = copy.deepcopy(self.Critic2)

        self.TargetCritic1.requires_grad_(False)
        self.TargetCritic2.requires_grad_(False)

        self.ActorOptimizer = torch.optim.Adam(self.Actor.parameters(),0.0003)
        self.CriticOptimizer1 = torch.optim.Adam(self.Critic1.parameters(),0.0003)
        self.CriticOptimizer2 = torch.optim.Adam(self.Critic2.parameters(),0.0003)

        self.logAlpha = torch.tensor(-1.6094)
        self.logAlpha.requires_grad = True
        
        
        self.TargetEntropy = -20

        self.AlphaOptimizer = torch.optim.Adam([self.logAlpha],0.0003)
        
        self.gamma = 0.99
        self.batch_size = 256

        self.replayBuffer = ReplayBuffer()

    def actionDecide(self,states):
        states = torch.tensor(states,dtype=torch.float32)
        states = states.unsqueeze(0)  
        with torch.no_grad():        
            action,log = self.Actor.sample(states)
            action = action.squeeze(0)
            action = action.tolist()
        
        return action
    def updateCritic(self):

        batch = self.replayBuffer.sample(batch_size=self.batch_size)
        if batch is None:
            return

        states = [exp[0] for exp in batch]
        actions = [exp[1] for exp in batch]
        rewards = [exp[2] for exp in batch]
        next_states = [exp[3] for exp in batch]
        dones = [exp[4] for exp in batch]
       
       
        states = torch.stack(states)
        actions = torch.stack(actions)
        next_states = torch.stack(next_states)
       
        rewards = torch.tensor(rewards,dtype=torch.float32)
        dones = torch.tensor(dones,dtype=torch.float32)

        print(states)
        print(actions)
        print(next_states)
        print(rewards)
        print(dones)


        



    def updateActor(self):
        pass

    def updateTarget(self):
        pass

class ReplayBuffer():
    def __init__(self):
        self.capacity = 100000
        self.buffer = deque(maxlen=self.capacity)

    def push(self,state,action,reward,next_state,done):   

        exp = (
            torch.as_tensor(state).detach().clone(),
            torch.as_tensor(action).detach().clone(),
            reward,
            torch.as_tensor(next_state).detach().clone(),
            done
        )
         
        self.buffer.append(exp)
    
    def sample(self,batch_size = 256):

            if len(self.buffer) < batch_size:    
                return None

            return random.sample(self.buffer,batch_size)

        

        
    def __len__(self):
        return len(self.buffer)
    
