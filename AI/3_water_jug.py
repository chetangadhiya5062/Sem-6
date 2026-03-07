from collections import deque

def solve_water_jug(cap_a, cap_b, target):
    start = (0, 0)
    queue = deque([(start, [start])])
    visited = {start}

    while queue:
        (a, b), path = queue.popleft()

        if a == target or b == target:
            print(f"Solved! Steps: {len(path)}")
            for step in path:
                print(f"  Jug A: {step[0]}L, Jug B: {step[1]}L")
            return path

        next_states = [
            (cap_a, b),         
            (a, cap_b),        
            (0, b),             
            (a, 0),             
            (max(0, a + b - cap_b), min(cap_b, a + b)),   # pour A -> B
            (min(cap_a, a + b), max(0, a + b - cap_a)),   # pour B -> A
        ]

        for state in next_states:
            if state not in visited:
                visited.add(state)
                queue.append((state, path + [state]))

    print("No solution found.")
    return None


solve_water_jug(cap_a=12, cap_b=14, target=3)
