# Claude's Goldfish

Didn't use AI for writing

*disclaimer: Im bad at explaining things*

This is a very small LLM made with C++ that uses vectors and the triagram method to learn.


**IMPORTANT things to know when running the code:**
- 10 RUNS - ~3 Seconds of Training
- 100 RUNS - ~30 Seconds of Training 
- Each run trains the AI on one random sentence pulled from the training datas.


## Specs:

- Only 4 Hidden Layers currently (Testing things right now)
- 32 weights inside a vector


## How to use:

**DOCS CONTAINING EXECUTABLES:**
- Windows: https://drive.google.com/file/d/1m86Yzu0U3TfryqVADSWZh90Dmb8S6ZLb/view?usp=sharing
- Linux: https://drive.google.com/file/d/1yyPi2UkIrW-e7r_LnzAPyPCr7SH1Cdme/view?usp=sharing


**Executable File (Windows) method**
- **1.** Go to this release: https://github.com/Aidnpatrick/MiniLocal/releases/tag/v1.0
- **2.** Download it
- **4.** Unzip it
- **3.** Run the file inside folder 

**Executable File (Linux) method**
- **1.** Go to google doc inside repo's description
- **2.** Download it
- **3.** Make a new folder and put the downloaded file inside
- **4.** Open a terminal and go to the folder where the file is
- **5.** Insert this command: ```chmod +x program``` 
- **6.** Then run this command: ```./program```

**Remote Repository method (For Pros)**
- **1:** Open VSCode and have a remote repo
- **2:** Search the name of this repo
- **3:** Install C++. Various ways of doing  it because of different operating systems.
- **4:** Run the code.

## Key words before reading:

- **ALPHA:** Controls how fast the AI learns
- **neural network:** an algorithm that recieves input and uses it's hidden layers to produce an output.
- **Epoch:** A singular round of going through the neural network


---

# PART 1:

## Database proccessing:

Before going through training, it needs to process it's training data and database.

### Training Data:

- A .txt file
- The neural network cannot proccess regular text, so we need to turn it's data into IDs.

For example:

| Word | ID |
|---|---:|
| Kitty | 0 |
| Car | 1 |
| Poop | 2 |

- Each ID has their own vector. A vector has their own set of weights. When vectors are created, their weights are random. So:

```text
word: Kitty, id : 0, vector: [0.1, 0.2, 0.23, 0.15, ...]
word: Car, id: 1, vector: [0.5, 0.2, 0.1, 0.7, ...]
```

- It puts unique words into a vocabulary

![Project screenshot](1761352869204.png)

### Database:

The database is important becuase since it contains the vectors and a trained nureal netowrk, we don't have to train the Ai all over again.

- A .csv file

---

# PART 2:

## How it trains:

The AI trains in rounds of setences.

This will be the sentence we will be using for this example

**I want a Kitty**

```text
word: I, ID : 10, vector: [0.1, 0.7, 0.4, 0.2]

word: want, ID : 25, vector: [0.2, 0.4, 0.6, 0.1]

word: a, ID: 2, vector: [0.9, 0.1, 0.5, 0.8]

word: Kitty, ID: 120, vector: [0.6, 0.4, 0.5, 0.6]
```

### 1. Break up trainingdata sentence and turn them into IDs

```text
I want a Kitty -> 10 25 2 120
```

### 2. Traverse through the ID sentence

(The neural network will try to predict the next ID). Since this is a triagram, the AI will try to predict next ID by using context, which is the current ID and the previous ID.

**current words:**

```text
I want
```

**word predicting:**

```text
a
```

### 3. To predict the next word, that where the neural network comes in.

---

## FORWARD PROPOGATION:

- Input into nureal netowrk: get the current ID and the previous ID's vector and combined them together. This will create set of weights and will go into the first hidden layer of the netowrk.

```text
10                          25

[0.1, 0.7, 0.4, 0.2] [0.2, 0.4, 0.6, 0.1]

              ↓

[0.1, 0.7, 0.4, 0.2, 0.2, 0.4, 0.6, 0.1]
```

- Each layer has neurons, which like vectors, also have weights.
- The neuron's number of weights should match the amount of weights the input has.
- For each neuron, multiply the first weight of the neuron to the first weight of the input, do the same thing for the second, third, fourth... and so on.
- After finishing multiplyying all of the wegihts for a neuron, sum it up.

### Example:

**Input:**

```text
[0.1, 0.7, 0.4, 0.2, 0.2, 0.4, 0.6, 0.1]
```

**Neuron #1:**

```text
[0.2, 0.4, 0.6, 0.5, 0.9, 0.1, 0.7, 0.3]
```

**Multiply (remember to sum it up):**

```text
(0.1 * 0.2) + (0.7 * 0.4) + (0.4 * 0.6) + (0.2 * 0.5) + (0.2 * 0.9) + (0.4 * 0.1) + (0.6 * 0.7) + (0.1 * 0.3) = 1.31
```

- This will be your first output. Do this with the other neurons.

- After getting all of the outputs, you use the activation function.

- The activation function helps decide how strongly the outputs wil move on to the next layer. There are many different type of them. The one we are gonna be using is RELU.

- RELU is very simple. It checks each of the outputs. If one of them is negative, it turns them into 0. Leaves the rest of them alone.

- You can now move on to the next layer.

- Note: the next layer's neuron's number of weights has to equal to the number of outputs.

- This layer (the 2nd layer) will have to mutliply the neuron's weights to the output we just got.

### Example:

**Outputs from the first layer:**

```text
1.31, 1.54
```

**Neuron #1 (2nd layer):**

```text
[0.2, 0.1]
```

**Multiply(sum them up too):**

```text
(1.31 * 0.2) + (1.54 * 0.1)
```

**Output:**

```text
0.416
```

- Remember to use the activation fcuntion(RELU) for this too.

- Then you repeat. Get the 0.416 and the other sums and move on again.

- IMPORTANT: Then you are at the last yaer and arre gonna use an activation function, don't use RELU. Use Softmax, which converts the numbers between 0 and 1.

- ANOTHER THING: The last layer's number of neurons is the amount of unique words in your vocabulary. Each neuron will repsent one of the word.

---

![Forward propagation diagram](understanding-forward-propagation-0-1640175094.webp)

---

- After finishing the network, you will have the result, which is the softmaxed outputs from the last layer.

- We will pick biggest output of the outputs.

- Since each of the output represents a word, we are basically picking the predicted word.

### Example:

**Final Layer's Softmaxed Outputs**

```text
0.2, id: 0
0.7, id: 1
0.2, id: 2
0.5, id: 3
```

- we picked 1 becuase it has highest output

- id 1 = Car

- Becuase the next word is supposed to be "a", the AI got it wrong.

- The loss is how much the AI needs to improve in order to get the right answer. It takes the actual next word's softmaxed output and puts it into this equation.

```text
- log(0.2) = 1.6094379124341003
```

-> this is our loss

the bigger the loss, the more we know the AI needs more practice.

## BACKPROPAGATION:

- This is where the AI learns from it's mistakes.

- Im not gonna go into full detail, but bascially it updates the weights using the gradient, input gradient, and delta.

### Step 1:

- Delta breaks apart the neural network and figures out what went wrong and which neuron's output contributed to the loss.

### Step 2:

- The input gradient calcualtees how much the loss will change make when the neuron's input (Used to change the vectors from the original inputs)

### Step 3:

- Gradient is what actually update the weights. the weight = gradient * delta's neuron

### Step 4:

- Changing the vectors from the original inputs, ( I want) 's vectors
- ALPHA * inputGradient

The higher the ALPHA, the more aggresive and fast the AI trains.

---
