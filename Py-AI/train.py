import os
import time
import math
import torch

from agent import SACAgent
from server import TCPServer
from goal_manager import goalManager
from reward import Reward


# --------------------------------------------------
# STATE NORMALIZATION
# --------------------------------------------------

def encodeState(states, target_angles):

    encoded = []

    for i in range(10):

        x = states[i * 3]
        y = states[i * 3 + 1]
        angle = states[i * 3 + 2]

        # Position normalization
        x = x / 1920.0
        y = y / 1080.0

        # Angle normalization
        angle = (angle + math.pi) % (2 * math.pi) - math.pi
        angle = angle / math.pi

        encoded.extend([x, y, angle])

    # Add target angles to the observation
    for angle in target_angles:

        angle = (angle + math.pi) % (2 * math.pi) - math.pi
        encoded.append(angle / math.pi)

    return encoded


# --------------------------------------------------
# CHECKPOINT
# --------------------------------------------------

def saveCheckpoint(agent, episode, step):

    os.makedirs("Py-AI/checkpoints", exist_ok=True)

    checkpoint = {

        "actor": agent.Actor.state_dict(),

        "critic1": agent.Critic1.state_dict(),
        "critic2": agent.Critic2.state_dict(),

        "target_critic1": agent.TargetCritic1.state_dict(),
        "target_critic2": agent.TargetCritic2.state_dict(),

        "actor_optimizer": agent.ActorOptimizer.state_dict(),
        "critic_optimizer1": agent.CriticOptimizer1.state_dict(),
        "critic_optimizer2": agent.CriticOptimizer2.state_dict(),

        "alpha": agent.logAlpha.detach().cpu(),

        "alpha_optimizer": agent.AlphaOptimizer.state_dict(),

        "episode": episode,
        "step": step
    }

    torch.save(
        checkpoint,
        "Py-AI/checkpoints/sac_checkpoint.pth"
    )

    print("Checkpoint saved!")


# --------------------------------------------------
# INITIALIZATION
# --------------------------------------------------

agent = SACAgent()

tcp = TCPServer()

goal = goalManager()

reward_system = Reward()

episode = 0
step = 0

stage_started = time.monotonic()

raw_state = tcp.receiveState()

if raw_state is None:
    print("Could not receive initial state.")
    tcp.close()
    raise SystemExit

stage = goal.getStage()

state = encodeState(
    raw_state,
    stage["angles"]
)

print("Training started!")


# --------------------------------------------------
# TRAINING LOOP
# --------------------------------------------------

try:

    while True:

        stage = goal.getStage()

        # 1. Select action
        action = agent.actionDecide(state)

        # 2. Send action to C++
        tcp.sendAction(action)

        # 3. Receive next physical state
        next_raw_state = tcp.receiveState()

        if next_raw_state is None:
            print("Connection lost.")
            break

        # 4. Calculate reward
        reward_value, stage_complete = reward_system.calculateReward(
            next_raw_state,
            stage
        )

        done = False

        current_time = time.monotonic()

        # 5. Check stage completion
        if stage_complete:

            goal.passStage()

            reward_system.reset()

            stage_started = current_time

            if goal.isFinished():

                done = True

                next_state = encodeState(
                    next_raw_state,
                    stage["angles"]
                )

            else:

                next_stage = goal.getStage()

                next_state = encodeState(
                    next_raw_state,
                    next_stage["angles"]
                )

                print("Stage completed:", stage["name"])

        else:

            # 6. Check stage time limit
            if current_time - stage_started >= stage["time_limit"]:

                reward_value -= 5

                print("Stage timeout:", stage["name"])

                stage_started = current_time

                reward_system.reset()

            next_state = encodeState(
                next_raw_state,
                stage["angles"]
            )

        # 7. Store experience
        agent.replayBuffer.push(
            state,
            action,
            reward_value,
            next_state,
            done
        )

        # 8. Update SAC
        if len(agent.replayBuffer) >= agent.batch_size:

            agent.updateCritic()

            agent.updateActor()

            agent.updateTarget()

        step += 1

        # 9. Update current state
        state = next_state
        raw_state = next_raw_state

        # 10. Episode completed
        if done:

            episode += 1

            print("================================")
            print("Flip completed!")
            print("Episode:", episode)
            print("Steps:", step)
            print("================================")

            saveCheckpoint(agent, episode, step)

            goal.reset()

            reward_system.reset()

            stage_started = time.monotonic()

            # Last stage is standing, so the next episode
            # starts from the current physical state.
            state = encodeState(
                raw_state,
                goal.getStage()["angles"]
            )

        # 11. Periodic checkpoint
        if step % 5000 == 0:

            saveCheckpoint(agent, episode, step)

            print("Step:", step)
            print("Replay Buffer:", len(agent.replayBuffer))

except KeyboardInterrupt:

    print("Training stopped by user.")

finally:

    saveCheckpoint(agent, episode, step)

    tcp.close()

    print("Training system closed.")