# Database Schemas

## Category

| Column | Type                |
| ------ | ------------------- |
| id     | INTEGER PRIMARY KEY |
| name   | TEXT UNIQUE         |

## DocumentType

| Column      | Type                |
| ----------- | ------------------- |
| id          | INTEGER PRIMARY KEY |
| category_id | INTEGER             |
| name        | TEXT UNIQUE         |

## Person

| Column | Type                |
| ------ | ------------------- |
| id     | INTEGER PRIMARY KEY |
| name   | TEXT                |
| role   | TEXT                |
| created_at | TEXT            |
| updated_at | TEXT            |

## PersonAlias

| Column    | Type    |
| --------- | ------- |
| id        | INTEGER PRIMARY KEY |
| person_id | INTEGER |
| alias     | TEXT    |

## DocumentTypeAlias

## Document

| Column            | Type                |
| ----------------- | ------------------- |
| id                | INTEGER PRIMARY KEY |
| person_id         | INTEGER             |
| document_type_id  | INTEGER             |
| original_filename | TEXT                |
| storage_path      | TEXT                |
| sha256            | TEXT UNIQUE         |
| created_at        | TEXT                |
| updated_at        | TEXT                |
| issue_date        | TEXT                |
| expiry_date       | TEXT                |
| status            | TEXT                |
| version           | INTEGER             |
| mime_type         | TEXT                |
| file_size         | INTEGER             |
| notes             | TEXT                |
| deleted_at        | TEXT                |