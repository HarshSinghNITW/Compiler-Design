"""
Train NLP/Transformer model to convert GCC error messages into human-readable explanations.
Project 71: Compiler Error Explanation Using NLP.
Uses a small transformer (T5 or BART) fine-tuned on (gcc_error -> human_explanation) pairs.
"""

from __future__ import annotations
import json
import os
import argparse
from pathlib import Path

import torch
from torch.utils.data import Dataset
from transformers import (
    AutoTokenizer,
    AutoModelForSeq2SeqLM,
    Seq2SeqTrainingArguments,
    Seq2SeqTrainer,
    DataCollatorForSeq2Seq,
)
class GCCErrorDataset(Dataset):
    """Dataset of (GCC error text, human explanation)."""

    def __init__(self, data_path: str, tokenizer, max_input_len: int = 128, max_target_len: int = 128):
        with open(data_path, "r", encoding="utf-8") as f:
            rows = json.load(f)
        self.pairs = [(r["gcc_error"], r["human_explanation"]) for r in rows]
        self.tokenizer = tokenizer
        self.max_input_len = max_input_len
        self.max_target_len = max_target_len

    def __len__(self):
        return len(self.pairs)

    def __getitem__(self, idx):
        src, tgt = self.pairs[idx]
        model_inputs = self.tokenizer(
            src,
            max_length=self.max_input_len,
            truncation=True,
            padding="max_length",
            return_tensors="pt",
        )
        labels = self.tokenizer(
            tgt,
            max_length=self.max_target_len,
            truncation=True,
            padding="max_length",
            return_tensors="pt",
        )
        return {
            "input_ids": model_inputs["input_ids"].squeeze(),
            "attention_mask": model_inputs["attention_mask"].squeeze(),
            "labels": labels["input_ids"].squeeze(),
        }


def train(
    data_path: str = "data/errors_dataset.json",
    model_name: str = "t5-small",
    output_dir: str = "model_compiler_explain",
    num_epochs: int = 5,
    batch_size: int = 8,
):
    device = "cuda" if torch.cuda.is_available() else "cpu"
    print(f"Using device: {device}")

    tokenizer = AutoTokenizer.from_pretrained(model_name)
    model = AutoModelForSeq2SeqLM.from_pretrained(model_name)

    dataset = GCCErrorDataset(data_path, tokenizer)
    # Small dataset: use same for train/eval for demo; for real use, split.
    train_size = int(0.9 * len(dataset))
    eval_size = len(dataset) - train_size
    train_dataset, eval_dataset = torch.utils.data.random_split(dataset, [train_size, eval_size])

    data_collator = DataCollatorForSeq2Seq(tokenizer, model=model, padding=True)

    training_args = Seq2SeqTrainingArguments(
        output_dir=output_dir,
        num_train_epochs=num_epochs,
        per_device_train_batch_size=batch_size,
        per_device_eval_batch_size=batch_size,
        warmup_steps=50,
        weight_decay=0.01,
        logging_steps=10,
        eval_strategy="epoch",
        save_strategy="epoch",
        load_best_model_at_end=True,
        report_to="none",
    )

    trainer = Seq2SeqTrainer(
        model=model,
        args=training_args,
        train_dataset=train_dataset,
        eval_dataset=eval_dataset,
        data_collator=data_collator,
        tokenizer=tokenizer,
    )

    trainer.train()
    trainer.save_model(output_dir)
    tokenizer.save_pretrained(output_dir)
    print(f"Model saved to {output_dir}")


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--data", default="data/errors_dataset.json", help="JSON dataset path")
    ap.add_argument("--model", default="t5-small", help="Base model (e.g. t5-small, facebook/bart-base)")
    ap.add_argument("--output", default="model_compiler_explain", help="Output dir for trained model")
    ap.add_argument("--epochs", type=int, default=5)
    ap.add_argument("--batch-size", type=int, default=8)
    args = ap.parse_args()
    train(
        data_path=args.data,
        model_name=args.model,
        output_dir=args.output,
        num_epochs=args.epochs,
        batch_size=args.batch_size,
    )
