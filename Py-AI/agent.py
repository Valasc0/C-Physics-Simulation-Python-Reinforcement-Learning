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

        self.logAlpha = torch.nn.Parameter(torch.tensor(-1.6094))
        self.logAlpha.requires_grad = True
        
        
        self.TargetEntropy = -20

        self.AlphaOptimizer = torch.optim.Adam([self.logAlpha],0.0003)
        
        self.gamma = 0.99
        self.batch_size = 256

        self.replayBuffer = ReplayBuffer()

        self.tau = 0.005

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
        rewards = rewards.unsqueeze(1)
        dones = dones.unsqueeze(1)

        with torch.no_grad():

            next_actions,next_log_props = self.Actor.sample(next_states)
            
            target_q1 = self.TargetCritic1(next_states,next_actions)
            target_q2 = self.TargetCritic2(next_states,next_actions)

            q = torch.min(target_q1,target_q2) - self.logAlpha.exp() * next_log_props

            target_q = rewards + self.gamma *(1-dones)*q

        current_q1 = self.Critic1(states, actions)
        current_q2 = self.Critic2(states, actions)

        loss1= torch.nn.functional.mse_loss(current_q1,target_q)
        loss2= torch.nn.functional.mse_loss(current_q2,target_q)

        self.CriticOptimizer1.zero_grad()
        self.CriticOptimizer2.zero_grad()
        
        loss1.backward()
        loss2.backward()
        
        self.CriticOptimizer1.step()
        self.CriticOptimizer2.step()
        
    def updateActor(self):
        batch = self.replayBuffer.sample(batch_size=self.batch_size)
        if batch is None:
            return

        states = [exp[0] for exp in batch]
        states = torch.stack(states)

        
        actions,log_probs = self.Actor.sample(states)
        
        for param in self.Critic1.parameters():
            param.requires_grad = False

        for param in self.Critic2.parameters():
            param.requires_grad = False
        
        q1 = self.Critic1(states,actions)
        q2 = self.Critic2(states,actions)

        

        q = torch.min(q1,q2)

        actor_loss = (self.logAlpha.exp() * log_probs - q).mean()
        self.ActorOptimizer.zero_grad()
        actor_loss.backward()
        self.ActorOptimizer.step()

        for param in self.Critic1.parameters():
            param.requires_grad = True

        for param in self.Critic2.parameters():
            param.requires_grad = True

        self.updateAlpha(log_probs=log_probs)

    def updateTarget(self):
        with torch.no_grad():
            for param,targetParam in zip(self.Critic1.parameters(),self.TargetCritic1.parameters()):
                targetParam.data.copy_(self.tau * param.data + (1-self.tau) * targetParam.data)

            for param,targetParam in zip(self.Critic2.parameters(),self.TargetCritic2.parameters()):
                targetParam.data.copy_(self.tau * param.data + (1-self.tau) * targetParam.data)

    def updateAlpha(self,log_probs):

        alpha_loss = -(self.logAlpha * (log_probs + self.TargetEntropy).detach()).mean()
        self.AlphaOptimizer.zero_grad()
        alpha_loss.backward()
        self.AlphaOptimizer.step()



class ReplayBuffer():
    def __init__(self):
        self.capacity = 100000
        self.buffer = deque(maxlen=self.capacity)

    def push(self, state, action, reward, next_state, done):

        exp = (
            torch.as_tensor(state, dtype=torch.float32).detach().clone(),
            torch.as_tensor(action, dtype=torch.float32).detach().clone(),
            float(reward),
            torch.as_tensor(next_state, dtype=torch.float32).detach().clone(),
            bool(done)
        )

        self.buffer.append(exp)
    
    def sample(self,batch_size = 256):

            if len(self.buffer) < batch_size:    
                return None

            return random.sample(self.buffer,batch_size)

        

        
    def __len__(self):
        return len(self.buffer)
    
