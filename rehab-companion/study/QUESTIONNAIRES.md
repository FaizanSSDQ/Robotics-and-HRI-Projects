# Questionnaires (after each condition)

Participant code: ______  Condition: ☐ A ☐ B  (the experimenter records which style A and B were)

## 1. Interest / enjoyment (Intrinsic Motivation Inventory subscale)

1 = not at all true · 4 = somewhat true · 7 = very true

| # | Statement | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|---|
| 1 | I enjoyed doing this activity very much. | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ |
| 2 | This activity was fun to do. | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ |
| 3 | I thought this was a boring activity. (R) | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ |
| 4 | This activity did not hold my attention at all. (R) | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ |
| 5 | I would describe this activity as very interesting. | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ |
| 6 | I thought this activity was quite enjoyable. | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ |
| 7 | While I was doing this activity, I was thinking about how much I enjoyed it. | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ | ☐ |

Score: mean of the 7 items after reversing items 3 and 4 (8 − answer).

## 2. Perception of the robot (Godspeed questionnaire, three scales)

Please rate your impression of the robot on these scales:

| Scale | 1 | 2 | 3 | 4 | 5 | |
|---|---|---|---|---|---|---|
| **Likeability** | | | | | | |
| Dislike | ☐ | ☐ | ☐ | ☐ | ☐ | Like |
| Unfriendly | ☐ | ☐ | ☐ | ☐ | ☐ | Friendly |
| Unkind | ☐ | ☐ | ☐ | ☐ | ☐ | Kind |
| Unpleasant | ☐ | ☐ | ☐ | ☐ | ☐ | Pleasant |
| Awful | ☐ | ☐ | ☐ | ☐ | ☐ | Nice |
| **Animacy** | | | | | | |
| Dead | ☐ | ☐ | ☐ | ☐ | ☐ | Alive |
| Stagnant | ☐ | ☐ | ☐ | ☐ | ☐ | Lively |
| Mechanical | ☐ | ☐ | ☐ | ☐ | ☐ | Organic |
| Artificial | ☐ | ☐ | ☐ | ☐ | ☐ | Lifelike |
| Inert | ☐ | ☐ | ☐ | ☐ | ☐ | Interactive |
| Apathetic | ☐ | ☐ | ☐ | ☐ | ☐ | Responsive |
| **Perceived intelligence** | | | | | | |
| Incompetent | ☐ | ☐ | ☐ | ☐ | ☐ | Competent |
| Ignorant | ☐ | ☐ | ☐ | ☐ | ☐ | Knowledgeable |
| Irresponsible | ☐ | ☐ | ☐ | ☐ | ☐ | Responsible |
| Unintelligent | ☐ | ☐ | ☐ | ☐ | ☐ | Intelligent |
| Foolish | ☐ | ☐ | ☐ | ☐ | ☐ | Sensible |

Score: mean of the items of each scale.

## 3. System Usability Scale

1 = strongly disagree · 5 = strongly agree

| # | Statement | 1 | 2 | 3 | 4 | 5 |
|---|---|---|---|---|---|---|
| 1 | I think that I would like to use this system frequently. | ☐ | ☐ | ☐ | ☐ | ☐ |
| 2 | I found the system unnecessarily complex. | ☐ | ☐ | ☐ | ☐ | ☐ |
| 3 | I thought the system was easy to use. | ☐ | ☐ | ☐ | ☐ | ☐ |
| 4 | I think that I would need the support of a technical person to be able to use this system. | ☐ | ☐ | ☐ | ☐ | ☐ |
| 5 | I found the various functions in this system were well integrated. | ☐ | ☐ | ☐ | ☐ | ☐ |
| 6 | I thought there was too much inconsistency in this system. | ☐ | ☐ | ☐ | ☐ | ☐ |
| 7 | I would imagine that most people would learn to use this system very quickly. | ☐ | ☐ | ☐ | ☐ | ☐ |
| 8 | I found the system very cumbersome to use. | ☐ | ☐ | ☐ | ☐ | ☐ |
| 9 | I felt very confident using the system. | ☐ | ☐ | ☐ | ☐ | ☐ |
| 10 | I needed to learn a lot of things before I could get going with this system. | ☐ | ☐ | ☐ | ☐ | ☐ |

Score: odd items (answer − 1), even items (5 − answer), sum × 2.5 → 0 to 100.

## 4. Perceived effort (Borg CR10)

How hard did the set feel? 0 = nothing at all · 3 = moderate · 5 = hard · 7 = very hard · 10 = maximal

Answer (0–10): ______

## Entering the scores

One row per participant and condition in `study/data/survey.csv`:

```
participant,condition,sus,imi_interest,godspeed_likeability,godspeed_animacy,godspeed_intelligence,perceived_effort
P01,social,77.5,5.43,4.2,3.5,3.8,3
P01,neutral,70.0,4.71,3.4,2.3,3.6,3
```

Then: `python tools/analyze_session.py --log logs/*.txt --survey study/data/survey.csv`

**Sources:** IMI interest/enjoyment subscale (Ryan & Deci, Self-Determination Theory);
Godspeed questionnaire (Bartneck, Kulić, Croft & Zoghbi, 2009); SUS (Brooke, 1996);
Borg CR10 scale (Borg, 1982).
