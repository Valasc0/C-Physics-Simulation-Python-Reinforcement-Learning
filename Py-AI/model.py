import torch
import torch.nn as nn
import torch.nn.functional as fnc
from torch.distributions import Normal

class Actor(nn.Module):

    def __init__(self,state_dim= 30,action_dim=20):
        super(Actor,self).__init__()

        # Hidden Layers
        self.fc1 = nn.Linear(state_dim,256)
        self.fc2 = nn.Linear(256,256)

        self.mean = nn.Linear(256,action_dim)
        self.log_std = nn.Linear(256,action_dim)

    def forward(self,state):

        x = fnc.relu(self.fc1(state))
        x = fnc.relu(self.fc2(x))

        mean = self.mean(x)

        log_std = self.log_std(x)
        log_std = torch.clamp(log_std,-20,2)

        return mean,log_std

    def sample(self,state):
        
        mean , log_std = self.forward(state)
        std = log_std.exp()
        distribution = Normal(mean,std)
        raw_action = distribution.rsample()
        action = torch.tanh(raw_action)

        log_prob = distribution.log_prob(raw_action)
        log_prob -= torch.log(1 - action.pow(2) + 1e-6)
        log_prob = log_prob.sum(dim=1, keepdim=True)

        return action, log_prob



class Critic(nn.Module):
    def __init__(self,state_dim=30,action_dim = 20):
        super(Critic,self).__init__()
        
        self.fc1 = nn.Linear(state_dim + action_dim,256)
        self.fc2= nn.Linear (256,256)

        self.Q_Val = nn.Linear(256,1)

    def forward(self,state,action):

        x = fnc.relu(self.fc1(torch.cat([state,action],dim=1)))
        x = fnc.relu(self.fc2(x))

        Q_val = self.Q_Val(x)

        return Q_val
        


